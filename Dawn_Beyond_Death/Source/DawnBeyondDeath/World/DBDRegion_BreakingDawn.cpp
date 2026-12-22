#include "World/DBDRegionDef.h"
#include "World/DBDNoise.h"

using namespace DBDWorld;
using DBDNoise::SmoothStep;

namespace
{
	/** THE BREAKING DAWN - "between states" (WORLDS.md section 4). Metres. 4 km x 2 km, the sun rising at the north-east cliff. */
	class FBreakingDawn final : public FDBDRegionDef
	{
	public:
		FBreakingDawn()
		{
			Id = TEXT("BreakingDawn");
			DisplayName = NSLOCTEXT("DBDRegion", "BreakingDawn", "The Breaking Dawn");
			ThisLevel = TEXT("Lvl_BreakingDawn");
			Seed = 4404;
			HalfExtent = FVector2D(M(2000), M(1000));
			PlayerStart = M2(-1800, -800);
			PlayerStartYaw = 35.0f;
			AmbientDrain = 0.0008f;                 // the dawn is kind
			DarknessDrain = 0.0015f;
			FarTerrainDrop = 1200.0f;

			Shrines = {
				{TEXT("BD_S1_Watchers"), M2(-1560, -640)},
				{TEXT("BD_S2_Thresholds"), M2(-760, -230)},
				{TEXT("BD_S3_Lake"), M2(-152, 75)},          // on the far shore, where the Echoes pass
				{TEXT("BD_S4_Stillness"), M2(330, -230)},
				{TEXT("BD_S5_LastRoad"), M2(1000, 300)},
			};
			auto Nest = [this](float X, float Y, int32 N) { Nests.Add({M2(X, Y), N}); };
			Nest(-1200, -420, 3); Nest(-1000, -600, 3); Nest(-1350, -150, 2); Nest(-900, -100, 2);     // remnants in the first third
			Corrupts.Reset();

			// WORLDS.md 4.3 - Memory Lake: Auren's Echoes walk its far shore, one for each of his falls, west to east as he does
			{
				FDBDEchoShoreSpawn Shore;
				for (int32 Deg = 168; Deg >= 12; Deg -= 6)
				{
					const FVector2D P = LakeShore(FMath::DegreesToRadians(float(Deg)), EchoPathOut);
					Shore.Path.Add(M2(P.X, P.Y));
				}
				EchoShores.Add(MoveTemp(Shore));
			}

			// SOREN.md 3.4 - the Last Road: the lantern, lit, every ~100 m between the standing figures of light, alternating sides
			{
				const FVector2D From(-300.0f, -100.0f), To(1740.0f, 560.0f);
				const FVector2D Dir = (To - From).GetSafeNormal();
				const FVector2D Side(-Dir.Y, Dir.X);
				for (int32 i = 0; i < 11; ++i)
				{
					const float Along = 950.0f + 100.0f * i;   // the straight, after the last threshold
					const FVector2D P = From + Dir * Along + Side * (i % 2 == 0 ? 7.0f : -7.0f);
					KeepsakeLanterns.Add({M2(P.X, P.Y), true, 0.0f});
				}
				// ...and three of the paired-wing reliefs from the earlier regions, lit, facing the road.
				for (int32 k = 0; k < 3; ++k)
				{
					const float Sgn = (k % 2 == 0) ? 1.0f : -1.0f;
					const FVector2D P = From + Dir * (1000.0f + 260.0f * k) + Side * (Sgn * 14.0f);
					const FVector2D Face = -Side * Sgn;
					const float Yaw = FMath::RadiansToDegrees(FMath::Atan2(Face.Y, Face.X));
					KeepsakeLanterns.Add({M2(P.X, P.Y), true, Yaw, EDBDKeepsake::WingRelief});
				}
			}

			// STORY.md Scene 18 - Soren is already waiting at the Dawn Terrace (the pillar ring at
			// the cliff edge) when Auren arrives on the road. He speaks the canon opening line
			// (DIALOGUE.md 4.1) and ASorenCharacter::BeginBossFight() fires instead of him walking
			// off; the fight, its memories and both endings are ADBDFinaleDirector (FINALE.md).
			SorenScenes.Add({TEXT("Dawn.Confrontation"), M2(1600, 500), M(15), M2(1690, 545), 210.0f,
			                  5.0f, 5.0f, M(12), TEXT("Dawn.Soren.01"), {}, 4.5f, true});

			// The road, every 40 m, to the Dawn Terrace where Soren waits (no gate: the fight is the way on).
			for (int32 i = 0; i + 1 < NumRoad; ++i)
			{
				const FVector2D A = RoadPt(i), To = RoadPt(i + 1);
				const int32 Steps = FMath::Max(1, FMath::RoundToInt(FVector2D::Distance(A, To) / 40.0f));
				for (int32 s = 0; s < Steps; ++s)
				{
					const FVector2D P = FMath::Lerp(A, To, static_cast<float>(s) / Steps);
					if (P.X > 1560.0f) break;
					Route.Add(M2(P.X, P.Y));
				}
			}
			Route.Add(M2(1600, 500));

			// AMBUSHES.md - one last stand of the dark in the first third, among the remnant nests; then the road is quiet to Soren.
			{
				FVector2D At = Route[0];
				for (const FVector2D& P : Route) if (FMath::Abs(P.X - M(-1100.0f)) < FMath::Abs(At.X - M(-1100.0f))) At = P;
				Ambushes.Add({TEXT("Dawn1"), NSLOCTEXT("DBDAmbush", "Dawn1", "The Last of the Dark"), At, {{4}, {3}}});
			}

			// (while Soren fights, the objective gives way to his bar at the top of the screen)
			Objectives = {
				{NSLOCTEXT("DBDObjective", "DawnRoad", "Walk the Last Road"),
				 NSLOCTEXT("DBDObjective", "DawnRoadDetail", "To the Dawn Terrace, at the cliff's edge."),
				 M2(1600, 500), NAME_None},
			};
		}

		// ── the road: a polyline that straightens into the Last Road ─────────
		static constexpr int32 NumRoad = 6;
		static const FVector2D& RoadPt(int32 I)
		{
			static const FVector2D P[NumRoad] = {FVector2D(-1800, -800), FVector2D(-1560, -640), FVector2D(-1100, -330), FVector2D(-700, -200), FVector2D(-300, -100), FVector2D(1740, 560)};
			return P[I];
		}
		static float RoadDist(float X, float Y, float* AlongOut = nullptr)
		{
			float Best = 1e9f;
			float Along = 0.0f;
			float Acc = 0.0f;
			for (int32 i = 0; i + 1 < NumRoad; ++i)
			{
				const FVector2D A = RoadPt(i), Bp = RoadPt(i + 1);
				const FVector2D D = Bp - A;
				const float L2 = D.SizeSquared();
				const float T = FMath::Clamp(FVector2D::DotProduct(FVector2D(X, Y) - A, D) / L2, 0.0f, 1.0f);
				const float Dist = FVector2D::Distance(FVector2D(X, Y), A + D * T);
				if (Dist < Best) { Best = Dist; Along = Acc + T * D.Size(); }
				Acc += D.Size();
			}
			if (AlongOut) *AlongOut = Along;
			return Best;
		}

		// ── Memory Lake: a long shallow basin beside the Hall of Thresholds, lying lower than the road, so the water and its
		//    far shore are in view the whole way through. It is long along the road and narrow across it: the Echoes on the far
		//    side have to be near enough to be seen (~70-110 m). Its shore rises gently all the way round, because the ground
		//    here climbs to the north-east and the water would otherwise stand clear of it in the south-west.
		static constexpr float LakeX = -114.5f, LakeY = 25.2f;
		static constexpr float LakeDirX = 0.9514f, LakeDirY = 0.3078f;         // the road's own direction here
		static constexpr float LakeLong = 110.0f, LakeWide = 45.0f;            // half sizes
		static constexpr float LakeDepth = 0.45f;        // knee-deep: it can be waded
		static constexpr float LakeShoreFrom = 12.0f, LakeShoreTo = 85.0f;     // the shore becomes the land's own shape over these
		static constexpr float EchoPathOut = 2.5f;       // the Echoes walk this far from the water's edge
		/** The point U along the lake and V across it (toward the far shore) from its middle, in metres. */
		static FVector2D LakePoint(float U, float V) { return FVector2D(LakeX + LakeDirX * U - LakeDirY * V, LakeY + LakeDirY * U + LakeDirX * V); }
		/** Metres from the water's edge: negative in the lake. */
		static float LakeEdge(float X, float Y)
		{
			const float Dx = X - LakeX, Dy = Y - LakeY;
			const float U = (Dx * LakeDirX + Dy * LakeDirY) / LakeLong;
			const float V = (Dy * LakeDirX - Dx * LakeDirY) / LakeWide;
			const float K = FMath::Sqrt(U * U + V * V);
			if (K < 0.05f) return -LakeWide;
			const float Slope = FMath::Sqrt(FMath::Square(U / LakeLong) + FMath::Square(V / LakeWide));
			const float T = FMath::Atan2(V, U);
			return K * (K - 1.0f) / Slope - (2.5f * FMath::Sin(2.0f * T + 0.6f) + 1.5f * FMath::Sin(5.0f * T + 1.0f));
		}
		/** The point Out metres outside the water's edge at angle T round the lake (0 = its far end, 90 degrees = the far shore). */
		static FVector2D LakeShore(float T, float Out)
		{
			const float U = LakeLong * FMath::Cos(T), V = LakeWide * FMath::Sin(T);
			float Lo = 0.3f, Hi = 2.5f;
			for (int32 i = 0; i < 20; ++i)
			{
				const float Mid = 0.5f * (Lo + Hi);
				const FVector2D P = LakePoint(U * Mid, V * Mid);
				(LakeEdge(P.X, P.Y) < Out ? Lo : Hi) = Mid;
			}
			return LakePoint(U * Lo, V * Lo);
		}
		/** The water's surface: just under the road's height some 50 m before the first threshold. */
		float LakeZ() const { return HeightBase(-235.0f, -79.0f) - 0.6f; }

		float HeightM(float X, float Y) const
		{
			const float Prog = FMath::Clamp(((X + 1800.0f) + (Y + 800.0f) * 0.7f) / 4900.0f, 0.0f, 1.0f);
			float H = 22.0f + 118.0f * DBDNoise::SmoothStep(0.0f, 1.0f, Prog);
			H += DBDNoise::Fbm2D(X / 380.0f, Y / 380.0f, Seed, 4) * 9.0f + DBDNoise::Fbm2D(X / 70.0f, Y / 70.0f, Seed + 2, 3) * 1.8f;
			// Memory Lake: its bed and shore
			const float Edge = LakeEdge(X, Y);
			if (Edge < LakeShoreTo)
			{
				const float Shore = LakeZ() + (Edge < 0.0f ? FMath::Max(0.05f * Edge, -LakeDepth) : 0.05f + 0.05f * Edge);
				H = FMath::Lerp(Shore, H, SmoothStep(LakeShoreFrom, LakeShoreTo, Edge));
			}
			// Watchers' Terrace platform
			H = FMath::Lerp(H, HeightBase(-1560.0f, -640.0f) + 4.0f, 1.0f - SmoothStep(30.0f, 60.0f, FMath::Sqrt(FMath::Square(X + 1560.0f) + FMath::Square(Y + 640.0f))));
			// the cliff at the north-east: the world ends and the sun comes over it
			H -= 210.0f * SmoothStep(0.0f, 30.0f, (X - 1800.0f) * 0.7f + (Y - 560.0f) * 0.7f);
			H -= 210.0f * SmoothStep(0.0f, 30.0f, (Y - 900.0f));
			// Dawn Terrace: a flat ring at the edge
			H = FMath::Lerp(H, HeightBase(1700.0f, 540.0f) + 1.0f, 1.0f - SmoothStep(95.0f, 125.0f, FMath::Sqrt(FMath::Square(X - 1690.0f) + FMath::Square(Y - 545.0f))));
			// road ribbon
			const float RD = RoadDist(X, Y);
			H = FMath::Lerp(RoadHeightM(X, Y), H, SmoothStep(5.0f, 22.0f, RD));
			return H;
		}

		float HeightBase(float X, float Y) const
		{
			const float Prog = FMath::Clamp(((X + 1800.0f) + (Y + 800.0f) * 0.7f) / 4900.0f, 0.0f, 1.0f);
			return 22.0f + 118.0f * DBDNoise::SmoothStep(0.0f, 1.0f, Prog);
		}
		float RoadHeightM(float X, float Y) const { return HeightBase(X, Y) + 0.3f * DBDNoise::Fbm2D(X / 90.0f, Y / 90.0f, Seed + 4, 2); }

		virtual float Height(float X, float Y) const override { return HeightM(X / 100.0f, Y / 100.0f) * 100.0f; }

		virtual FColor TerrainColour(float X, float Y, float Z, const FVector& Normal) const override
		{
			const float Xm = X / 100.0f, Ym = Y / 100.0f;
			const float Rock = FMath::Clamp((1.0f - Normal.Z) * 3.2f, 0.0f, 1.0f);
			const float Road = 1.0f - SmoothStep(3.5f, 5.0f, RoadDist(Xm, Ym));
			// the ground is turning: first light kisses the ridges toward the north-east
			const float Life = FMath::Clamp((Xm + 1800.0f) / 3600.0f + 0.25f * DBDNoise::Fbm2D(Xm / 50.0f, Ym / 50.0f, Seed + 9, 3), 0.0f, 1.0f);
			return FColor(static_cast<uint8>(Rock * 255), static_cast<uint8>(Road * 255), static_cast<uint8>(Life * 120), 255);
		}

		virtual FDBDAtmosphere Atmosphere() const override
		{
			FDBDAtmosphere A;
			A.SkyZenith = FLinearColor(0.012f, 0.02f, 0.075f);
			A.SkyHorizon = FLinearColor(0.35f, 0.12f, 0.10f);
			A.SkyGround = FLinearColor(0.05f, 0.03f, 0.04f);
			A.GlowColor = FLinearColor(1.0f, 0.55f, 0.2f);
			A.GlowDirection = FVector(0.75f, 0.62f, 0.07f);
			A.GlowPower = 500.0f;
			A.GlowStrength = 40.0f;
			A.FogColor = FLinearColor(0.20f, 0.11f, 0.11f);
			A.FogDensity = 0.0011f;
			A.FogHeightFalloff = 0.0025f;
			A.FogStartDistance = 800.0f;
			A.SunColor = FLinearColor(1.0f, 0.62f, 0.34f);
			A.SunIntensity = 6.0f;
			A.SunRotation = FRotator(-7.0f, 222.0f, 0.0f);      // low, from the north-east
			A.SkyLightColor = FLinearColor(0.35f, 0.25f, 0.4f);
			A.SkyLightIntensity = 2.2f;
			A.FillColor = FLinearColor(0.45f, 0.35f, 0.7f);
			A.FillIntensity = 1.5f;
			A.FillRotation = FRotator(-25.0f, 40.0f, 0.0f);
			A.ParticleColor = FLinearColor(1.0f, 0.8f, 0.5f);
			A.ParticleCount = 700;
			A.ParticleFall = -12.0f;
			A.ParticleSize = 3.0f;
			return A;
		}

		virtual void MaterialPaths(TArray<FString>& Out) const override
		{
			Out = {TEXT("/Game/World/Materials/MI_Dawn_Terrain"), TEXT("/Game/World/Materials/MI_Dawn_Stone"), TEXT("/Game/World/Materials/MI_Dawn_DarkStone"),
			       TEXT("/Game/World/Materials/MI_Dawn_Wood"), TEXT("/Game/World/Materials/MI_Dawn_Ember"), TEXT("/Game/World/Materials/MI_Dawn_Statue"),
			       TEXT("/Game/World/Materials/MI_Dawn_Water"), TEXT("/Game/World/Materials/MI_Dawn_Beam")};
		}

		virtual void BuildChunk(const FIntPoint& Coord, const FBox2D& Bounds, FDBDMeshBuilder& B) const override;
		virtual void BuildBeacon(FDBDMeshBuilder& B) const override;

	private:
		void RoadAt(float Along, float& X, float& Y, float& DirX, float& DirY) const
		{
			float Acc = 0.0f;
			for (int32 i = 0; i + 1 < NumRoad; ++i)
			{
				const FVector2D A = RoadPt(i), Bp = RoadPt(i + 1);
				const float L = FVector2D::Distance(A, Bp);
				if (Along <= Acc + L || i + 2 == NumRoad)
				{
					const float T = FMath::Clamp((Along - Acc) / L, 0.0f, 1.0f);
					const FVector2D P = A + (Bp - A) * T;
					const FVector2D D = (Bp - A).GetSafeNormal();
					X = P.X; Y = P.Y; DirX = D.X; DirY = D.Y;
					return;
				}
				Acc += L;
			}
		}
	};

	bool NearDawn(const FBox2D& Bounds, float Xm, float Ym, float Rm)
	{
		const float X = Xm * 100.0f, Y = Ym * 100.0f, R = Rm * 100.0f;
		return X + R >= Bounds.Min.X && X - R <= Bounds.Max.X && Y + R >= Bounds.Min.Y && Y - R <= Bounds.Max.Y;
	}
	FColor Warm(FDBDRng& R, uint8 Glow = 0) { return DBDColor(static_cast<uint8>(R.Range(70, 210)), Glow, static_cast<uint8>(R.Range(0, 50))); }
}

void FBreakingDawn::BuildChunk(const FIntPoint& Coord, const FBox2D& Bounds, FDBDMeshBuilder& B) const
{
	FDBDRng R(Coord.X, Coord.Y, Seed);
	const FVector2D Size = Bounds.GetSize();
	auto Pick = [&]() { return FVector2D(Bounds.Min.X + R.Float() * Size.X, Bounds.Min.Y + R.Float() * Size.Y); };

	// nothing is strewn where the Echoes walk
	auto OnEchoPath = [](const FVector2D& P) { return FMath::Abs(LakeEdge(P.X / 100.0f, P.Y / 100.0f) - EchoPathOut) < 5.0f; };

	// scattered stones, a few young shoots of light, fallen masonry
	for (int32 i = 0; i < 16; ++i)
	{
		const FVector2D P = Pick();
		if (RoadDist(P.X / 100.0f, P.Y / 100.0f) < 6.0f || OnEchoPath(P)) continue;
		const FVector G = GroundAt(P.X, P.Y);
		if (Height(P.X, P.Y) < 0) continue;
		if (R.Chance(0.6f)) B.Rock(G - FVector(0, 0, 8), R.Range(35.0f, 150.0f), Warm(R), Coord.X * 31 + Coord.Y * 7 + i, DBDSection::DarkStone);
		else
		{
			// shoots: tiny gold-tipped stems
			for (int32 k = 0; k < 5; ++k)
			{
				const FVector Q = G + FVector(R.Range(-90, 90), R.Range(-90, 90), 0);
				B.Strut(DBDSection::Wood, Q, Q + FVector(R.Range(-8, 8), R.Range(-8, 8), R.Range(30, 90)), 3.0f, 1.0f, 4, DBDColor(220, 0, 0), i * 5 + k);
				B.Ellipsoid(DBDSection::Glow, Q + FVector(0, 0, R.Range(30, 90)), FVector(6, 6, 9), FQuat::Identity, 5, 3, DBDColor(255, 255, 0), 0.0f, i + k);
			}
		}
	}
	// broken ruins as we pass the Cathedral gate, thinning to nothing
	if (Coord.X < 4 && Coord.Y < 4)
	{
		for (int32 i = 0; i < 4; ++i)
		{
			const FVector2D P = Pick();
			if (RoadDist(P.X / 100.0f, P.Y / 100.0f) < 8.0f || OnEchoPath(P)) continue;
			B.Column(GroundAt(P.X, P.Y), R.Range(500.0f, 2200.0f), R.Range(80.0f, 150.0f), Warm(R), Coord.X * 3 + i, R.Range(0.2f, 0.9f));
		}
	}

	// Watchers' Terrace: a balustraded platform looking back at the Cathedral
	if (NearDawn(Bounds, -1560, -640, 70))
	{
		const FVector G(M(-1560.0f), M(-640.0f), M(HeightBase(-1560.0f, -640.0f) + 4.0f));
		B.Cylinder(DBDSection::Stone, G - FVector(0, 0, 60), M(46.0f), M(44.0f), 60, 28, DBDColor(200, 0, 0), true);
		for (int32 i = 0; i < 22; ++i)
		{
			FDBDRng Rb(i, 1, Seed);
			const float A = PI * 0.5f + PI * (i - 11.0f) / 11.0f * 0.9f;         // open to the west
			B.Column(G + FVector(FMath::Cos(A) * M(44.0f), FMath::Sin(A) * M(44.0f), 0), Rb.Range(200.0f, 320.0f), 40.0f, Warm(Rb), 50 + i, Rb.Chance(0.2f) ? 0.5f : 0.0f, false, true, 0.0f, 8);
		}
	}
	// the Hall of Thresholds: nine arches along the road, each with more light through it
	for (int32 i = 0; i < 9; ++i)
	{
		const float Along = 1800.0f + i * 55.0f;
		float X, Y, Dx, Dy;
		RoadAt(Along, X, Y, Dx, Dy);
		if (!NearDawn(Bounds, X, Y, 40)) continue;
		const float Yaw = FMath::RadiansToDegrees(FMath::Atan2(Dy, Dx)) - 90.0f;
		const float Z = M(HeightBase(X, Y));
		const float S = 1.0f + i * 0.04f;
		B.Arch(FVector(M(X), M(Y), Z), Yaw, M(10.0f) * S, M(7.5f) * S, M(9.0f) * S, 300.0f, 700.0f, 300.0f, DBDColor(static_cast<uint8>(120 + i * 12), 0, 0), 300 + i, 0.0f, 0.0f, true, 15);
		for (int32 k = 0; k <= i; ++k)
		{
			B.BoxYaw(DBDSection::Beam, FVector(M(X), M(Y), Z + M(8.0f * S)), FVector(M(4.5f) * S, 20.0f + k * 12.0f, M(8.0f) * S), Yaw, DBDColor(255, 0, 0), 0.0f, 400 + i * 10 + k);
		}
	}
	// the Stillness: one living tree
	if (NearDawn(Bounds, 300, -250, 40))
	{
		const FVector G = GroundAt(M(300.0f), M(-250.0f), -30.0f);
		B.DeadTree(G, 1500.0f, 46.0f, 77, DBDColor(150, 0, 0), 4);
		for (int32 i = 0; i < 40; ++i)
		{
			FDBDRng Rl(i, 3, Seed);
			B.Ellipsoid(DBDSection::Glow, G + FVector(Rl.Range(-700, 700), Rl.Range(-700, 700), Rl.Range(900, 1900)), FVector(Rl.Range(20, 46), Rl.Range(20, 46), Rl.Range(10, 22)), FQuat::Identity, 6, 3,
			            DBDColor(255, 255, 0), 0.2f, 200 + i);
		}
	}
	// Memory Lake: still ash-water, reaching a little under the shore all round. Drawn once, by the chunk its middle is in.
	if (B.InClip(FVector2D(M(LakeX), M(LakeY))))
	{
		const FVector Mid(M(LakeX), M(LakeY), M(LakeZ()));
		auto Rim = [&](int32 i) { const FVector2D P = LakeShore(2.0f * PI * i / 72, 8.0f); return FVector(M(P.X), M(P.Y), Mid.Z); };
		for (int32 i = 0; i < 72; ++i) B.Tri(DBDSection::Water, Mid, Rim(i), Rim((i + 1) % 72), DBDColor(255, 0, 0));
	}
	// the Last Road: standing figures of light, every ~110 m on alternating sides
	for (int32 k = 0; k < 30; ++k)
	{
		FDBDRng Rf(k, 88, Seed);
		const float Along = 2400.0f + k * 110.0f;
		float X, Y, Dx, Dy;
		RoadAt(Along, X, Y, Dx, Dy);
		if (!NearDawn(Bounds, X, Y, 20)) continue;
		const float Side = (k & 1) ? 1.0f : -1.0f;
		const float Px = X - Dy * Side * 9.0f, Py = Y + Dx * Side * 9.0f;
		B.Statue(FVector(M(Px), M(Py), M(HeightBase(Px, Py))), FMath::RadiansToDegrees(FMath::Atan2(-Dy * Side, Dx * Side)), 380.0f, DBDColor(255, 0, 0), k, false, k % 3, DBDSection::Beam);
	}
	// Dawn Terrace: a ring of broken pillars at the cliff edge
	if (NearDawn(Bounds, 1690, 545, 130))
	{
		FDBDRng Rt(1, 1, Seed);
		const float Z = M(HeightBase(1690.0f, 545.0f) + 1.0f);
		for (int32 i = 0; i < 26; ++i)
		{
			const float A = 2 * PI * i / 26.0f;
			const float Rad = M(96.0f) + Rt.Range(-300.0f, 300.0f);
			B.Column(FVector(M(1690.0f) + FMath::Cos(A) * Rad, M(545.0f) + FMath::Sin(A) * Rad, Z), Rt.Range(700.0f, 3200.0f), Rt.Range(110.0f, 220.0f), Warm(Rt, 30), 500 + i, Rt.Range(0.0f, 0.8f), Rt.Chance(0.3f));
		}
		B.Cylinder(DBDSection::Stone, FVector(M(1690.0f), M(545.0f), Z - 20.0f), M(16.0f), M(15.0f), 70, 24, DBDColor(220, 0, 0), true);
	}
}

void FBreakingDawn::BuildBeacon(FDBDMeshBuilder& B) const
{
	// the light on the horizon that grows: a pale gold pillar standing at the edge of the world
	B.Cylinder(DBDSection::Beam, FVector(M(1690.0f), M(545.0f), M(HeightBase(1690.0f, 545.0f))), M(9.0f), M(30.0f), M(700.0f), 20, DBDColor(255, 0, 0), false);
}

TSharedRef<FDBDRegionDef> DBDMakeBreakingDawn()
{
	return MakeShared<FBreakingDawn>();
}
