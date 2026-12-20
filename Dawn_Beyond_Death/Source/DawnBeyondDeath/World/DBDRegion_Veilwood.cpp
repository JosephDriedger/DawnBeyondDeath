#include "World/DBDRegionDef.h"
#include "World/DBDNoise.h"

using namespace DBDWorld;
using DBDNoise::SmoothStep;

namespace
{
	/** VEILWOOD - "the forest does not want to be navigated" (WORLDS.md section 2). Authoring in metres. */
	class FVeilwood final : public FDBDRegionDef
	{
	public:
		FVeilwood()
		{
			Id = TEXT("Veilwood");
			DisplayName = NSLOCTEXT("DBDRegion", "Veilwood", "Veilwood");
			ThisLevel = TEXT("Lvl_Veilwood");
			Seed = 2202;
			HalfExtent = FVector2D(M(1600), M(1600));
			// On the Lantern Road, facing along it: the first thing he sees is the line of lamps going north (WORLDS.md 0.4).
			// (At x = 0 he woke 50 m off the road among the trunks, and one stood so close behind him the camera collapsed.)
			PlayerStart = M2(RoadX(-1405.0f) - 2.0f, -1405);
			PlayerStartYaw = 90.0f;
			AmbientDrain = 0.0024f;        // the forest drains twice as fast (0.24 %/s)
			DarknessDrain = 0.0035f;
			FarTerrainDrop = 1500.0f;

			// A shrine on the road just behind where he arrives, its glow over him: the forest drains Light twice as fast
			// as Ashen Rise and the first clearing is 400 m on, so a death before he had knelt anywhere sent him back here
			// with too little Light to reach any shrine at all.
			Shrines.Add({TEXT("VW_S0_Threshold"), M2(RoadX(-1412.0f), -1412)});
			// Lantern clearings with a stone lantern-shrine each
			for (int32 i = 0; i < 5; ++i)
			{
				const float Ym = -1000.0f + i * 500.0f;
				Shrines.Add({FName(*FString::Printf(TEXT("VW_S%d_Lantern"), i + 1)), M2(RoadX(Ym) + 26.0f, Ym)});
			}
			Shrines.Add({TEXT("VW_S6_MarshHidden"), M2(930, 960)});
			Shrines.Add({TEXT("VW_S7_TitanSummit"), M2(300, 4)});

			auto Nest = [this](float X, float Y, int32 N) { Nests.Add({M2(X, Y), N}); };
			for (int32 i = 0; i < 8; ++i) Nest(-150 + (i % 4) * 140, -480 + (i / 4) * 200, 3);         // The Tangle x8
			Nest(-600, -1000, 3); Nest(500, -1100, 3); Nest(-800, 100, 3); Nest(700, -300, 3);
			Nest(-500, 500, 3); Nest(500, 500, 3); Nest(-300, 800, 3); Nest(200, 1100, 3);
			Nest(820, 860, 4); Nest(980, 1010, 4); Nest(900, 700, 4); Nest(1100, 900, 4);            // Spore Marsh heavy
			Nest(-1050, 640, 3); Nest(-300, 1250, 3); Nest(-1100, -700, 3); Nest(1100, -800, 3);

			// Corrupt scenes (WORLDS.md 2.4) - the first is the Kneeling Grove
			Corrupts = {
				{TEXT("KneelingGrove"), M2(GroveX(), 300), 200.0f, true},
				// north of the Kneeling Grove, so the first Corrupt Auren meets on the road is the one Soren watches him with
				// (STORYPATH.md 3.2; the Sentry stood on the road 500 m before the grove, the Sleeper beside the second shrine)
				{TEXT("Sentry"), M2(RoadX(860.0f) + 4.0f, 860), 270.0f, false},
				{TEXT("WeepingPairA"), M2(-520, 260), 20.0f, true},
				{TEXT("WeepingPairB"), M2(-514, 266), 200.0f, true},
				{TEXT("Sleeper"), M2(RoadX(500.0f) + 22.0f, 500), 0.0f, true},          // lying at the fourth lantern
				{TEXT("HarvesterA"), M2(680, 1200), 0.0f, false},
				{TEXT("HarvesterB"), M2(720, 1200), 180.0f, false},
				{TEXT("HarvesterC"), M2(700, 1230), 90.0f, false},
				{TEXT("HarvesterD"), M2(740, 1170), 270.0f, false},
				{TEXT("BellRinger"), M2(-905, -190), 90.0f, true},
				{TEXT("Guardian"), M2(-260, 690), 270.0f, false},                       // under the Canopy Walk, off the road (it stood inside the third ambush's ring)
				{TEXT("Mirror"), M2(-780, -330), 0.0f, true},
				{TEXT("ForkCorrupt"), M2(ForkCorruptX, ForkCorruptY), 150.0f, true},     // kneeling between the true road and the false
			};
			Gates.Add({M2(0, 1560), 90.0f, TEXT("/Game/Maps/Regions/Lvl_CathedralOfSilence"), M(30)});

			// DIALOGUE.md 2.2/2.3 - Soren is heard, never seen, between the trees
			// SOREN.md 3.2 - the paired wings, carved on a stele by the first road; he stands a half-step in front
			KeepsakeLanterns.Add({M2(26, -1380), false, -90.0f, EDBDKeepsake::WingRelief});
			// (all of them after he has spoken at the Kneeling Grove: Veil.Soren.01 is his first line, STORY.md Scene 9)
			DialogueTriggers.Add({TEXT("Veil.Soren.04"), M2(930, 960), M(12), false, TEXT("Veil.SorenIntervenes")});      // the Spore Marsh glade
			DialogueTriggers.Add({TEXT("Veil.Soren.06"), M2(0, 1490), M(18), false, TEXT("Veil.SorenIntervenes")});       // approaching the gate, low Repentance
			DialogueTriggers.Add({TEXT("Veil.Soren.07"), M2(0, 1490), M(18), false, TEXT("Veil.SorenIntervenes")});       // approaching the gate, high Repentance

			// STORY.md Scene 9 - Soren steps between Auren and the Kneeling Grove Corrupt and speaks
			// for the first time (DIALOGUE.md 2.1, canon), then steps aside. The Corrupt is untouched -
			// the player still makes the purify/destroy choice.
			SorenScenes.Add({TEXT("Veil.SorenIntervenes"), M2(GroveX(), 300), M(25), M2(GroveX() - 5.0f, 290), 270.0f,
			                  4.5f, 7.0f, M(6), TEXT("Veil.Soren.01")});

			// STORY.md Scene 8 - Echo Memory: Before the Fall, at the Drowned Chapel (WORLDS.md 2.3:
			// "Echo memory of Auren & Soren as companions, lighting a lantern together"). Silent - no
			// subtitles (DIALOGUE.md 3.2's rule for memory Echoes applies here too).
			// SOREN.md beat A (The Oath): now a real vignette - the same beat id, so a save made before it keeps it seen.
			// It plays at the first Lantern Clearing, on the road (STORYPATH.md 3.2): the Lantern Road is the vigil-lantern's
			// road (SOREN.md 3.2), and at the Drowned Chapel, 840 m off it, no one who followed the lamps ever saw it.
			MemoryVignettes.Add({TEXT("Veil.EchoBeforeTheFall"), TEXT("Oath"), M2(RoadX(-1000.0f) + 8.0f, -1000), M(26), 0.0f, FVector2D(M(4), 0.0f)});

			// SOREN.md beat C (Teaching): Soren steadies Auren's Beam - at the Lantern Clearing below the Titan, on the road
			// (it was at the Standing Stones, 960 m off it), the clearing before the Kneeling Grove where Auren holds his own
			MemoryVignettes.Add({TEXT("Veil.MemTeaching"), TEXT("Teaching"), M2(RoadX(0.0f) + 8.0f, 0), M(26), 0.0f, FVector2D(M(4), 0.0f)});

			// SOREN.md 3.2 - the line that slips: north of the Kneeling Grove, after the first purification choice
			DialogueTriggers.Add({TEXT("Veil.Soren.08"), M2(RoadX(420.0f), 420), M(12), false, TEXT("Veil.SorenIntervenes")});

			// STORY.md Scene 10 / WORLDS.md "Grace 3: The Fork" - the ForkCorrupt rises and steps
			// into the Lurkers blocking the false-road fork, clearing the path. Unearned - the
			// player did nothing to cause it, and what happens to the Corrupt afterwards is left
			// to the player's imagination (no destroy/purify sequence fires here).
			// The road forks (STORYPATH.md 3.2): the true road runs on north under its lit lamps, a false one turns north-west
			// under lamps long gone out, and Lurkers come down it. The Corrupt kneels in the V and steps into the false
			// road's mouth, between them and Auren. The trigger spans the fork and the fifth Lantern Clearing beside it: at
			// 18 m on the road alone, a walk that went to the clearing's shrine passed 20 m east of it and the Grace never came.
			CorruptGraceScenes.Add({TEXT("Veil.Grace3"), M2(-10, 985), M(30), M(24), M2(-58, 993), M(70), 4.0f,
			                        EDBDAbility::LightStep});      // FINALE.md §2: the Fork gives Light Step
			Nest(-112, 1027, 4);                                   // on the false road

			// The Lantern Road north, through the Kneeling Grove (Soren's first words) and the Fork (Light Step), to the gate.
			auto RoadTo = [this](float FromY, float ToY) { for (float Y = FromY; Y < ToY; Y += 40.0f) Route.Add(M2(RoadX(Y), Y)); };
			RoadTo(-1395.0f, 280.0f);
			Route.Add(M2(GroveX() - 3.0f, 300));      // the Kneeling Grove is on the road
			RoadTo(340.0f, 1550.0f);
			Route.Add(M2(0, 1560));

			// AMBUSHES.md - the dark rises on the Lantern Road: Spitters from the second on, Corrupts from the third.
			auto Ambush = [this](const TCHAR* AmbushId, const FText& AmbushName, float Y, TArray<FDBDAmbushWave> Waves)
			{
				Ambushes.Add({FName(AmbushId), AmbushName, M2(RoadX(Y), Y), MoveTemp(Waves)});
			};
			Ambush(TEXT("Veil1"), NSLOCTEXT("DBDAmbush", "Veil1", "The Threshold Roots"), -1200.0f, {{4}});
			Ambush(TEXT("Veil2"), NSLOCTEXT("DBDAmbush", "Veil2", "Among the Lamps"), -750.0f, {{3, 1}, {4}});
			Ambush(TEXT("Veil3"), NSLOCTEXT("DBDAmbush", "Veil3", "North of the Grove"), 700.0f, {{4, 1}, {3, 0, 1}});
			Ambush(TEXT("Veil4"), NSLOCTEXT("DBDAmbush", "Veil4", "Past the Fork"), 1200.0f, {{4, 1}, {4}});
			Ambush(TEXT("Veil5"), NSLOCTEXT("DBDAmbush", "Veil5", "The Root Cathedral's Nave"), 1450.0f, {{4, 1}, {4}, {0, 0, 2}});

			Objectives = {
				{NSLOCTEXT("DBDObjective", "VeilRoad", "Follow the Lantern Road"),
				 NSLOCTEXT("DBDObjective", "VeilRoadDetail", "North through the trees, from lamp to lamp."),
				 M2(GroveX(), 300), TEXT("Veil.SorenIntervenes")},
				// the first choice (STORYPATH.md 1.4): named, and let go once he is well past
				{NSLOCTEXT("DBDObjective", "VeilAngel", "Reach the kneeling angel"),
				 NSLOCTEXT("DBDObjective", "VeilAngelDetail", "Hold the Beam on him to free him, or end him."),
				 M2(GroveX(), 300), TEXT("Corrupt.Veilwood.KneelingGrove"), M(120)},
				{NSLOCTEXT("DBDObjective", "VeilFork", "Find the fork in the road"),
				 NSLOCTEXT("DBDObjective", "VeilForkDetail", "Where the road divides, something kneels between the ways."),
				 M2(RoadX(982.0f), 982), TEXT("Veil.Grace3"), M(150)},
				{NSLOCTEXT("DBDObjective", "VeilGate", "Reach the Root Cathedral"),
				 NSLOCTEXT("DBDObjective", "VeilGateDetail", "Up the nave of the great trees, to the door beyond."),
				 M2(0, 1560), NAME_None},
			};
		}

		/** The Lantern Road's line (m). Its last stretch turns onto x = 0, up the Root Cathedral's nave and through its door to the
		 *  gate: it used to run past the nave outside its western trees and end 49 m from the gate. */
		/** The Kneeling Grove (Soren's first words, STORY.md Scene 9) stands on the Lantern Road: it was 110 m off it, and anyone following the road never met him. */
		static float GroveX() { return RoadX(300.0f) + 12.0f; }

		/** The Fork (STORYPATH.md 3.2): where the false road leaves the Lantern Road, and the Corrupt kneeling in the V (m). */
		static constexpr float ForkY = 960.0f;
		static constexpr float ForkCorruptX = -30.0f, ForkCorruptY = 986.0f;
		/** The false road: off the Lantern Road at the Fork, north-west into the dark, its lamps gone out (m). */
		static TArrayView<const FVector2D> FalseRoad()
		{
			static const FVector2D Pts[] = {{-6.5f, ForkY}, {-45.0f, 985.0f}, {-110.0f, 1025.0f}, {-190.0f, 1070.0f}, {-280.0f, 1110.0f}, {-360.0f, 1130.0f}};
			return Pts;
		}
		/** Distance (m) to the false road; huge away from its corner of the forest. */
		static float FalseRoadDist(float Xm, float Ym)
		{
			if (Xm > 30.0f || Xm < -400.0f || Ym < 920.0f || Ym > 1170.0f) return 1.0e4f;
			const TArrayView<const FVector2D> P = FalseRoad();
			float Best = 1.0e4f;
			for (int32 i = 0; i + 1 < P.Num(); ++i)
			{
				Best = FMath::Min(Best, FMath::PointDistToSegment(FVector(Xm, Ym, 0), FVector(P[i], 0), FVector(P[i + 1], 0)));
			}
			return Best;
		}
		static float RoadX(float Y) { return (55.0f * FMath::Sin(Y / 310.0f) + 22.0f * FMath::Sin(Y / 105.0f + 0.7f)) * (1.0f - SmoothStep(1170.0f, 1320.0f, Y)); }

		float HeightM(float X, float Y) const
		{
			float H = DBDNoise::Fbm2D(X / 420.0f, Y / 420.0f, Seed, 4) * 13.0f + DBDNoise::Fbm2D(X / 95.0f, Y / 95.0f, Seed + 3, 3) * 3.2f +
			          DBDNoise::Ridged2D(X / 700.0f, Y / 700.0f, Seed + 5, 3) * 8.0f;
			const float Dist = FMath::Abs(X - RoadX(Y));
			// lowlands
			H -= 8.0f * (1.0f - SmoothStep(120.0f, 330.0f, FMath::Sqrt(FMath::Square((X - 100.0f) / 1.3f) + FMath::Square(Y + 300.0f))));   // Tangle
			H -= 9.0f * (1.0f - SmoothStep(80.0f, 300.0f, FMath::Sqrt(FMath::Square(X - 900.0f) + FMath::Square(Y - 900.0f))));                // Spore Marsh
			H -= 10.0f * (1.0f - SmoothStep(30.0f, 140.0f, FMath::Sqrt(FMath::Square(X + 900.0f) + FMath::Square(Y + 200.0f))));               // chapel pool
			// the Lantern Titan's mound
			H += 16.0f * (1.0f - SmoothStep(20.0f, 130.0f, FMath::Sqrt(FMath::Square(X - 300.0f) + FMath::Square(Y))));
			// the Root Cathedral platform
			H += 14.0f * SmoothStep(1240.0f, 1340.0f, Y);
			// clearings: flat, at the height of the road beside them
			auto Clearing = [&](float Cx, float Cy, float R)
			{
				const float D = FMath::Sqrt(FMath::Square(X - Cx) + FMath::Square(Y - Cy));
				const float T = 1.0f - SmoothStep(R * 0.7f, R * 1.3f, D);
				if (T > 0.0f)
				{
					const float Ref = 0.5f * (DBDNoise::Fbm2D(Cx / 420.0f, Cy / 420.0f, Seed, 4) * 13.0f);
					H = FMath::Lerp(H, Ref, T);
				}
			};
			for (int32 i = 0; i < 5; ++i)
			{
				const float Ym = -1000.0f + i * 500.0f;
				Clearing(RoadX(Ym) + 26.0f, Ym, 34.0f);
			}
			Clearing(GroveX(), 300.0f, 40.0f);
			Clearing(-780.0f, -330.0f, 24.0f);
			// the forest closes in as hills at the region's edge
			H += 45.0f * SmoothStep(1440.0f, 1620.0f, FMath::Abs(X));
			H += 45.0f * (1.0f - SmoothStep(-1620.0f, -1480.0f, Y));
			// the Lantern Road: a graded ribbon swallowed by roots
			// (it climbs onto the Root Cathedral's platform with the ground, rather than cutting through it)
			const float RoadH = 0.45f * DBDNoise::Fbm2D(Y / 260.0f, 2.0f, Seed + 8, 2) * 13.0f + 14.0f * SmoothStep(1240.0f, 1340.0f, Y);
			H = FMath::Lerp(RoadH, H, SmoothStep(5.0f, 20.0f, FalseRoadDist(X, Y)));   // the false road, graded the same (it meets the true one level)
			H = FMath::Lerp(RoadH, H, SmoothStep(6.0f, 26.0f, Dist));
			return H;
		}

		virtual float Height(float X, float Y) const override { return HeightM(X / 100.0f, Y / 100.0f) * 100.0f; }

		virtual FColor TerrainColour(float X, float Y, float Z, const FVector& Normal) const override
		{
			const float Xm = X / 100.0f, Ym = Y / 100.0f;
			const float Moss = FMath::Clamp(0.55f + 0.5f * DBDNoise::Fbm2D(Xm / 9.0f, Ym / 9.0f, Seed + 71, 3) - (1.0f - Normal.Z) * 2.0f, 0.0f, 1.0f);
			const float Road = FMath::Max(1.0f - SmoothStep(3.0f, 5.0f, FMath::Abs(Xm - RoadX(Ym))), 1.0f - SmoothStep(2.5f, 4.5f, FalseRoadDist(Xm, Ym)));
			float Bio = FMath::Max(0.0f, DBDNoise::Fbm2D(Xm / 26.0f, Ym / 26.0f, Seed + 73, 3) - 0.35f) * 2.0f;
			Bio = FMath::Max(Bio, 0.9f * (1.0f - SmoothStep(60.0f, 230.0f, FMath::Sqrt(FMath::Square(Xm - 900.0f) + FMath::Square(Ym - 900.0f)))));
			return FColor(static_cast<uint8>((1.0f - Moss) * 255), static_cast<uint8>(Road * 255), static_cast<uint8>(FMath::Clamp(Bio, 0.0f, 1.0f) * 255), 255);
		}

		virtual FDBDAtmosphere Atmosphere() const override
		{
			FDBDAtmosphere A;
			A.SkyZenith = FLinearColor(0.0008f, 0.002f, 0.004f);
			A.SkyHorizon = FLinearColor(0.006f, 0.02f, 0.022f);
			A.SkyGround = FLinearColor(0.002f, 0.004f, 0.004f);
			A.GlowColor = FLinearColor(0.35f, 0.95f, 0.75f);
			A.GlowDirection = FVector(0.0f, 1.0f, 0.02f);
			A.GlowPower = 20.0f;      // the north sky is brighter: through the canopy, the way on (WORLDS.md 0.4)
			A.GlowStrength = 2.4f;
			A.FogColor = FLinearColor(0.02f, 0.055f, 0.055f);
			A.FogDensity = 0.013f;
			A.FogHeightFalloff = 0.006f;
			A.FogStartDistance = 200.0f;
			A.SunColor = FLinearColor(0.45f, 0.75f, 0.85f);
			A.SunIntensity = 2.6f;
			A.SunRotation = FRotator(-58.0f, 25.0f, 0.0f);
			A.SkyLightColor = FLinearColor(0.1f, 0.2f, 0.22f);
			A.SkyLightIntensity = 1.6f;
			A.FillColor = FLinearColor(0.5f, 0.38f, 0.85f);
			A.FillIntensity = 1.3f;
			A.ExposureBias = 0.9f;               // dark, but not so dark that the bark, the ground and the road are lost
			A.FillRotation = FRotator(-20.0f, 200.0f, 0.0f);
			A.ParticleColor = FLinearColor(0.35f, 1.0f, 0.75f);
			A.ParticleCount = 700;
			A.ParticleRadius = 2600.0f;
			A.ParticleFall = -22.0f;         // spores rise
			A.ParticleSize = 4.0f;
			return A;
		}

		virtual void MaterialPaths(TArray<FString>& Out) const override
		{
			Out = {TEXT("/Game/World/Materials/MI_Veil_Terrain"), TEXT("/Game/World/Materials/MI_Veil_Stone"), TEXT("/Game/World/Materials/MI_Veil_DarkStone"),
			       TEXT("/Game/World/Materials/MI_Veil_Wood"), TEXT("/Game/World/Materials/MI_Veil_Glow"), TEXT("/Game/World/Materials/MI_Veil_Canopy"),
			       TEXT("/Game/World/Materials/MI_Veil_Water"), TEXT("/Game/World/Materials/MI_Veil_Beam")};
		}

		virtual void BuildChunk(const FIntPoint& Coord, const FBox2D& Bounds, FDBDMeshBuilder& B) const override;
		virtual void BuildBeacon(FDBDMeshBuilder& B) const override;

	private:
		float ForestDensity(float Xm, float Ym) const
		{
			float D = 0.9f + 0.4f * DBDNoise::Fbm2D(Xm / 90.0f, Ym / 90.0f, Seed + 91, 2);
			D *= SmoothStep(6.0f, 20.0f, FMath::Abs(Xm - RoadX(Ym)));                                    // the road stays open
			D *= SmoothStep(5.0f, 16.0f, FalseRoadDist(Xm, Ym));                                         // ...and so does the false one
			D *= 1.0f + 0.7f * (1.0f - SmoothStep(120.0f, 330.0f, FMath::Sqrt(FMath::Square((Xm - 100.0f) / 1.3f) + FMath::Square(Ym + 300.0f))));   // The Tangle is dense
			for (int32 i = 0; i < 5; ++i)
			{
				const float Yc = -1000.0f + i * 500.0f;
				D *= SmoothStep(30.0f, 46.0f, FMath::Sqrt(FMath::Square(Xm - RoadX(Yc) - 26.0f) + FMath::Square(Ym - Yc)));
			}
			D *= SmoothStep(44.0f, 70.0f, FMath::Sqrt(FMath::Square(Xm - GroveX()) + FMath::Square(Ym - 300.0f)));      // Kneeling Grove
			D *= SmoothStep(20.0f, 40.0f, FMath::Sqrt(FMath::Square(Xm + 780.0f) + FMath::Square(Ym + 330.0f)));
			D *= SmoothStep(70.0f, 110.0f, FMath::Sqrt(FMath::Square(Xm - 300.0f) + FMath::Square(Ym)));             // the Titan stands alone
			D *= 1.0f - 0.85f * (1.0f - SmoothStep(80.0f, 240.0f, FMath::Sqrt(FMath::Square(Xm - 900.0f) + FMath::Square(Ym - 900.0f))));   // marsh: thin
			return FMath::Max(D, 0.0f);
		}

		void GreatTree(FDBDMeshBuilder& B, const FVector& Base, float Height, float Girth, uint32 TreeSeed, bool bTitan = false) const;
		void Lantern(FDBDMeshBuilder& B, const FVector& Base, uint32 LampSeed, bool bDead = false) const;
		void Landmarks(const FBox2D& Bounds, FDBDMeshBuilder& B) const;
		void Scatter(const FIntPoint& Coord, const FBox2D& Bounds, FDBDMeshBuilder& B) const;
	};

	bool NearVeil(const FBox2D& Bounds, float Xm, float Ym, float Rm)
	{
		const float X = Xm * 100.0f, Y = Ym * 100.0f, R = Rm * 100.0f;
		return X + R >= Bounds.Min.X && X - R <= Bounds.Max.X && Y + R >= Bounds.Min.Y && Y - R <= Bounds.Max.Y;
	}
}

void FVeilwood::GreatTree(FDBDMeshBuilder& B, const FVector& Base, float Height, float Girth, uint32 TreeSeed, bool bTitan) const
{
	if (!B.Visible(Base, Height * 0.6f + Girth * 6.0f)) return;
	FDBDRng R(TreeSeed * 2654435761U + 5U);
	const FColor Bark = DBDColor(static_cast<uint8>(R.Range(60, 210)), 0, static_cast<uint8>(R.Range(30, 160)));
	// corkscrewing trunk
	const int32 Rings = 12;
	TArray<FVector> Pts;
	TArray<float> Rad;
	const float Turns = R.Range(0.8f, 2.2f) * (R.Chance(0.5f) ? 1.0f : -1.0f);
	const float Wob = Girth * R.Range(0.4f, 1.1f);
	const float Ph = R.Range(0, 6.28f);
	for (int32 i = 0; i <= Rings; ++i)
	{
		const float T = static_cast<float>(i) / Rings;
		const float A = Ph + T * Turns * 2 * PI;
		Pts.Add(Base + FVector(FMath::Sin(A) * Wob * T, FMath::Cos(A) * Wob * T, Height * T - 60.0f));
		Rad.Add(Girth * (1.0f - 0.55f * T) * (1.0f + 0.10f * FMath::Sin(T * 17.0f + Ph)));
	}
	B.Tube(DBDSection::Wood, Pts, Rad, 9, Bark, 0.07f, TreeSeed, false, false);
	// roots like drowned cables
	const int32 Roots = R.Int(5, 8);
	for (int32 k = 0; k < Roots; ++k)
	{
		const float A = 2 * PI * k / Roots + R.Range(-0.3f, 0.3f);
		const float Len = Girth * R.Range(2.6f, 5.0f);
		TArray<FVector> P;
		TArray<float> Rd;
		const FVector Start = Base + FVector(FMath::Cos(A) * Girth * 0.3f, FMath::Sin(A) * Girth * 0.3f, Girth * R.Range(1.2f, 2.6f));
		for (int32 i = 0; i <= 5; ++i)
		{
			const float T = static_cast<float>(i) / 5.0f;
			P.Add(Start + FVector(FMath::Cos(A + 0.4f * T) * Len * T, FMath::Sin(A + 0.4f * T) * Len * T, -Girth * 2.4f * T * T * 0.6f - Girth * 0.9f * T));
			Rd.Add(Girth * FMath::Lerp(0.5f, 0.10f, T));
		}
		B.Tube(DBDSection::Wood, P, Rd, 6, Bark, 0.1f, TreeSeed + k, false, true);
	}
	// limbs and canopy: a dark ceiling
	const FVector Top = Pts.Last();
	const int32 Limbs = bTitan ? 9 : R.Int(3, 5);
	for (int32 k = 0; k < Limbs; ++k)
	{
		const float A = 2 * PI * k / Limbs + R.Range(-0.4f, 0.4f);
		const float Len = Height * R.Range(0.25f, 0.42f);
		const FVector Mid = Top + FVector(FMath::Cos(A), FMath::Sin(A), R.Range(0.25f, 0.6f)) * Len * 0.6f;
		const FVector End = Top + FVector(FMath::Cos(A) * Len, FMath::Sin(A) * Len, Len * R.Range(0.2f, 0.7f));
		TArray<FVector> P = {Top - FVector(0, 0, Height * 0.06f), Mid, End};
		TArray<float> Rd = {Girth * 0.42f, Girth * 0.28f, Girth * 0.1f};
		B.Tube(DBDSection::Wood, P, Rd, 6, Bark, 0.08f, TreeSeed + 40 + k, false, true);
		B.Ellipsoid(DBDSection::Special, End + FVector(0, 0, Height * 0.05f), FVector(Len * R.Range(0.5f, 0.85f), Len * R.Range(0.5f, 0.85f), Len * R.Range(0.16f, 0.3f)),
		            FQuat::Identity, 8, 5, DBDColor(static_cast<uint8>(R.Range(0, 255)), 0, 0), 0.35f, TreeSeed + 60 + k);
	}
	B.Ellipsoid(DBDSection::Special, Top + FVector(0, 0, Height * 0.05f), FVector(Height * 0.45f, Height * 0.45f, Height * 0.14f), FQuat::Identity, 9, 5,
	            DBDColor(static_cast<uint8>(R.Range(0, 255)), 0, 0), 0.3f, TreeSeed + 99);
	// bracket fungus glowing on the trunk, and threads of light in the bark
	const int32 Brackets = R.Int(2, 6);
	for (int32 k = 0; k < Brackets; ++k)
	{
		const float T = R.Range(0.05f, 0.5f);
		const int32 Idx = FMath::Clamp(static_cast<int32>(T * Rings), 0, Rings);
		const float A = R.Range(0, 2 * PI);
		const float Rd = Rad[Idx];
		B.Ellipsoid(DBDSection::Glow, Pts[Idx] + FVector(FMath::Cos(A) * Rd, FMath::Sin(A) * Rd, 0), FVector(Rd * 0.5f, Rd * 0.5f, Rd * 0.12f),
		            FQuat(FVector::UpVector, A), 7, 3, DBDColor(255, 255, 0), 0.1f, TreeSeed + 120 + k);
	}
}

void FVeilwood::Lantern(FDBDMeshBuilder& B, const FVector& Base, uint32 LampSeed, bool bDead) const
{
	if (!B.Visible(Base, 500)) return;
	B.Cylinder(DBDSection::DarkStone, Base, 14, 9, 340, 6, DBDColor(90, 0, 80), false);
	B.Cylinder(DBDSection::DarkStone, Base + FVector(0, 0, 340), 40, 30, 12, 8, DBDColor(90, 0, 80), true);
	if (bDead)
	{
		// the false road's lamps went out long ago: a dark globe. (Lit in the forest's cold glow, they read the same white as
		// the true road's gold through the fog and the bloom - the fork showed two lit roads. The lit road is the way.)
		B.Ellipsoid(DBDSection::DarkStone, Base + FVector(0, 0, 384), FVector(30, 30, 40), FQuat::Identity, 8, 5, DBDColor(60, 0, 60), 0.15f, LampSeed);
		return;
	}
	// the flame: the warm wayfinding gold, big enough that a string of them reads down the road in the dark
	B.Ellipsoid(DBDSection::Lamp, Base + FVector(0, 0, 392), FVector(34, 34, 48), FQuat::Identity, 8, 5, DBDColor(255, 255, 0), 0.0f, LampSeed);
}

void FVeilwood::BuildChunk(const FIntPoint& Coord, const FBox2D& Bounds, FDBDMeshBuilder& B) const
{
	Scatter(Coord, Bounds, B);
	Landmarks(Bounds, B);
}

void FVeilwood::Scatter(const FIntPoint& Coord, const FBox2D& Bounds, FDBDMeshBuilder& B) const
{
	FDBDRng R(Coord.X, Coord.Y, Seed);
	const FVector2D Size = Bounds.GetSize();
	auto Pick = [&]() { return FVector2D(Bounds.Min.X + R.Float() * Size.X, Bounds.Min.Y + R.Float() * Size.Y); };

	// great trees (density from the forest map, thinned near landmarks)
	const FVector2D C = Bounds.GetCenter();
	const float Dens = ForestDensity(C.X / 100.0f, C.Y / 100.0f);
	const int32 Trees = FMath::RoundToInt(Dens * 7.0f * R.Range(0.7f, 1.3f));
	for (int32 i = 0; i < Trees; ++i)
	{
		const FVector2D P = Pick();
		if (R.Float() > ForestDensity(P.X / 100.0f, P.Y / 100.0f) * 1.3f) continue;
		GreatTree(B, GroundAt(P.X, P.Y), R.Range(3200.0f, 6500.0f), R.Range(280.0f, 520.0f), Coord.X * 911 + Coord.Y * 313 + i);
	}
	// glowing fungus clusters, mossy stones, fallen limbs
	const int32 Small = 26;
	for (int32 i = 0; i < Small; ++i)
	{
		const FVector2D P = Pick();
		if ((FMath::Abs(P.X / 100.0f - RoadX(P.Y / 100.0f)) < 5.0f || FalseRoadDist(P.X / 100.0f, P.Y / 100.0f) < 4.0f) && R.Chance(0.9f)) continue;
		const FVector G = GroundAt(P.X, P.Y);
		const float Roll = R.Float();
		if (Roll < 0.45f)
		{
			for (int32 k = 0; k < R.Int(2, 5); ++k)
			{
				B.Ellipsoid(DBDSection::Glow, G + FVector(R.Range(-60, 60), R.Range(-60, 60), 10), FVector(R.Range(12, 34), R.Range(12, 34), R.Range(6, 16)),
				            FQuat::Identity, 6, 3, DBDColor(255, 255, 0), 0.15f, Coord.X * 31 + i * 7 + k);
			}
		}
		else if (Roll < 0.75f)
		{
			B.Rock(G + FVector(0, 0, -8), R.Range(40.0f, 170.0f), DBDColor(static_cast<uint8>(R.Range(40, 200)), 0, 220), Coord.X * 19 + Coord.Y * 23 + i, DBDSection::DarkStone);
		}
		else
		{
			const float A = R.Range(0, 2 * PI);
			B.Strut(DBDSection::Wood, G + FVector(0, 0, 40), G + FVector(FMath::Cos(A) * R.Range(300, 800), FMath::Sin(A) * R.Range(300, 800), 40 + R.Range(0, 60)), R.Range(25, 60),
			        R.Range(12, 28), 6, DBDColor(120, 0, 150), Coord.X * 41 + i);
		}
	}
	// hanging spore threads: thin glowing filaments dropping from the canopy
	{
		const int32 N = R.Int(2, 6);
		for (int32 i = 0; i < N; ++i)
		{
			const FVector2D P = Pick();
			const FVector G = GroundAt(P.X, P.Y);
			const float H = R.Range(400.0f, 1400.0f);
			B.Strut(DBDSection::Glow, G + FVector(0, 0, R.Range(1500.0f, 3000.0f)), G + FVector(R.Range(-30, 30), R.Range(-30, 30), R.Range(150.0f, 900.0f)), 2.5f, 1.2f, 4,
			        DBDColor(255, 255, 0), Coord.X * 5 + i);
			(void)H;
		}
	}
	// lantern posts along the road every ~18 m, alternating sides: through the fog the next two or three always show
	{
		const float YMin = Bounds.Min.Y / 100.0f, YMax = Bounds.Max.Y / 100.0f;
		for (int32 k = FMath::CeilToInt(YMin / 18.0f); k <= FMath::FloorToInt(YMax / 18.0f); ++k)
		{
			FDBDRng Rl(k, 4, Seed + 12);
			if (Rl.Chance(0.08f)) continue;   // a few have gone out; the line must still read as a line
			const float Ym = k * 18.0f;
			const float Side = (k & 1) ? 1.0f : -1.0f;
			const float Xm = RoadX(Ym) + Side * 5.2f;
			if (!NearVeil(Bounds, Xm, Ym, 1.0f)) continue;
			Lantern(B, GroundAt(M(Xm), M(Ym)), k);
		}
	}
	// the false road's lamps: the same posts, gone out - a road no one keeps, and not the way
	{
		const TArrayView<const FVector2D> P = FalseRoad();
		float Next = 14.0f;     // the first clear of the Lantern Road's own lamps
		float Arc = 0.0f;
		int32 k = 0;
		for (int32 i = 0; i + 1 < P.Num(); ++i)
		{
			const FVector2D A = P[i], D = P[i + 1] - P[i];
			const float Len = D.Size();
			const FVector2D Side(-D.Y / Len, D.X / Len);
			while (Next <= Arc + Len)
			{
				const FVector2D Q = A + D * ((Next - Arc) / Len) + Side * ((k & 1) ? 4.6f : -4.6f);
				if (NearVeil(Bounds, Q.X, Q.Y, 1.0f)) Lantern(B, GroundAt(M(Q.X), M(Q.Y)), 7000 + k, true);
				Next += 18.0f;
				++k;
			}
			Arc += Len;
		}
	}
}

void FVeilwood::Landmarks(const FBox2D& Bounds, FDBDMeshBuilder& B) const
{
	// Lantern Clearings: a ring of standing stones around the shrine
	for (const FDBDShrineSpawn& S : Shrines)
	{
		if (!B.Visible(FVector(S.Pos.X, S.Pos.Y, 0), 1400)) continue;
		const FVector G = GroundAt(S.Pos.X, S.Pos.Y, -20.0f);
		FDBDRng R(FMath::RoundToInt(S.Pos.X), FMath::RoundToInt(S.Pos.Y), Seed);
		B.Cylinder(DBDSection::Stone, G, 520, 400, 50, 16, DBDColor(200, 0, 100), true);     // (the sides lean less than 45 degrees: steeper cannot be walked up)
		B.Cylinder(DBDSection::Stone, G + FVector(0, 0, 50), 260, 180, 40, 12, DBDColor(210, 0, 100), true);
		if (FMath::Abs(S.Pos.X / 100.0f - RoadX(S.Pos.Y / 100.0f)) < 10.0f) continue;     // one on the road keeps the road open: no ring
		for (int32 i = 0; i < 7; ++i)
		{
			const float A = 2 * PI * i / 7.0f;
			B.Cylinder(DBDSection::DarkStone, G + FVector(FMath::Cos(A) * 1300, FMath::Sin(A) * 1300, 0), R.Range(70, 110), R.Range(30, 50), R.Range(280, 480), 5, DBDColor(120, 0, 160), false, 0.1f, i);
		}
	}
	// Drowned Chapel: half-sunk in the black pool
	if (NearVeil(Bounds, -900, -200, 100))
	{
		const float PoolZ = HeightM(-900.0f, -200.0f) - 3.5f;
		B.Cylinder(DBDSection::Water, FVector(M(-900), M(-200), M(PoolZ)), 9500, 9500, 10, 28, DBDColor(255, 0, 0), true);
		const FVector G = FVector(M(-900), M(-200), M(PoolZ) - 200);
		B.Arch(G, 0.0f, 900, 700, 600, 260, 500, 200, DBDColor(170, 0, 220), 3, 0.15f, 30.0f, true, 15);
		B.Wall(G + FVector(-1100, -300, 0), G + FVector(-1100, 1400, 0), 1500, 240, DBDColor(150, 0, 230), 4, 0.6f, DBDSection::DarkStone);
		B.Wall(G + FVector(1100, -300, 0), G + FVector(1100, 1400, 0), 1500, 240, DBDColor(150, 0, 230), 5, 0.6f, DBDSection::DarkStone);
		for (int32 i = 0; i < 8; ++i)
		{
			B.Column(G + FVector(-700 + (i % 4) * 470, 300 + (i / 4) * 700, 0), 1100, 80, DBDColor(160, 0, 220), 10 + i, 0.4f, false);
		}
	}
	// Lantern Titan: a hollow tree 60 m across with a spiral ramp inside and a pale glowing crown
	if (NearVeil(Bounds, 300, 0, 100))
	{
		const FVector G = GroundAt(M(300), 0, -100.0f);
		FDBDRng R(300, 0, Seed);
		const float Rad = M(30.0f);
		const int32 Seg = 26;
		for (int32 s = 0; s < Seg; ++s)
		{
			const float A0 = 2 * PI * s / Seg, A1 = 2 * PI * (s + 1) / Seg;
			const float Gap = (s == 3 || s == 4) ? 1.0f : 0.0f;      // the doorway
			if (Gap > 0.0f) continue;
			const float H = M(R.Range(78.0f, 96.0f));
			const FVector P0 = G + FVector(FMath::Cos(A0) * Rad, FMath::Sin(A0) * Rad, 0);
			const FVector P1 = G + FVector(FMath::Cos(A1) * Rad, FMath::Sin(A1) * Rad, 0);
			const FVector In0 = G + FVector(FMath::Cos(A0) * (Rad - 320), FMath::Sin(A0) * (Rad - 320), 0);
			const FVector In1 = G + FVector(FMath::Cos(A1) * (Rad - 320), FMath::Sin(A1) * (Rad - 320), 0);
			const FColor C = DBDColor(static_cast<uint8>(R.Range(60, 200)), 0, 80);
			B.Quad(DBDSection::Wood, P0, P1, P1 + FVector(0, 0, H), P0 + FVector(0, 0, H), C);
			B.Quad(DBDSection::Wood, In1, In0, In0 + FVector(0, 0, H), In1 + FVector(0, 0, H), C);
			B.Quad(DBDSection::Wood, In0, In1, P1 + FVector(0, 0, H) + (In1 - P1) * 0.0f, P0 + FVector(0, 0, H) + (In0 - P0) * 0.0f, C);
			// glowing veins inside
			if (R.Chance(0.4f))
			{
				B.Strut(DBDSection::Glow, In0 + FVector(0, 0, R.Range(500, 5000)), In0 + FVector(0, 0, R.Range(5000, 8000)), 6, 3, 4, DBDColor(255, 255, 0), s);
			}
		}
		// spiral ramp up the inside wall
		for (int32 i = 0; i < 140; ++i)
		{
			const float A = i * 0.16f;
			const float Rr = Rad - 700;
			B.BoxYaw(DBDSection::Wood, G + FVector(FMath::Cos(A) * Rr, FMath::Sin(A) * Rr, 160 + i * 52), FVector(420, 300, 24), FMath::RadiansToDegrees(A) + 90, DBDColor(150, 0, 90), 0.02f, i);
		}
		// the crown platform and its lantern-glow canopy
		B.Cylinder(DBDSection::Wood, G + FVector(0, 0, 7400), 2400, 2300, 90, 22, DBDColor(180, 0, 60), true);
		B.Ellipsoid(DBDSection::Glow, G + FVector(0, 0, 9600), FVector(3600, 3600, 900), FQuat::Identity, 12, 6, DBDColor(255, 255, 0), 0.12f, 7);
	}
	// Standing Stones: twelve monoliths carved with angels
	if (NearVeil(Bounds, -1000, 700, 60))
	{
		for (int32 i = 0; i < 12; ++i)
		{
			const float A = 2 * PI * i / 12.0f;
			const FVector G = GroundAt(M(-1000) + FMath::Cos(A) * 3600, M(700) + FMath::Sin(A) * 3600, -60.0f);
			B.Cylinder(DBDSection::DarkStone, G, 200, 140, 1300 + (i % 3) * 200, 4, DBDColor(140, 60, 200), false, 0.03f, i);
			B.Statue(G + FVector(0, 0, 200), FMath::RadiansToDegrees(A) + 180.0f, 700, DBDColor(200, 40, 100), i, false, i % 3, DBDSection::Stone);
		}
	}
	// Withered Orchard: rows of dead fruit trees
	if (NearVeil(Bounds, 700, 1200, 150))
	{
		for (int32 row = -6; row <= 6; ++row)
		{
			for (int32 col = -8; col <= 8; ++col)
			{
				FDBDRng R(row, col, Seed + 21);
				if (R.Chance(0.15f)) continue;
				const FVector G = GroundAt(M(700) + col * 1000 + R.Range(-80, 80), M(1200) + row * 1000 + R.Range(-80, 80));
				B.DeadTree(G, R.Range(400, 750), R.Range(14, 26), row * 31 + col, DBDColor(210, 0, 100), 3);
			}
		}
	}
	// Root Cathedral: a natural nave of trunk-pillars with an arched door of grown wood and stone
	if (NearVeil(Bounds, 0, 1420, 120))
	{
		const float Z0 = HeightM(0.0f, 1420.0f);
		for (int32 row = 0; row < 9; ++row)
		{
			for (int32 side = -1; side <= 1; side += 2)
			{
				FDBDRng R(row, side, Seed + 33);
				const FVector G = FVector(M(side * 22.0f), M(1330.0f + row * 22.0f), M(Z0));
				if (!B.Visible(G, 9000)) continue;
				GreatTree(B, G, 5200.0f + R.Range(0, 1200), 480.0f, 500 + row * 3 + side);
				B.Column(G + FVector(-side * 700, 0, 0), 900, 90, DBDColor(150, 0, 200), 600 + row, 0.7f, false);
			}
		}
		B.Arch(FVector(0, M(1530), M(Z0)), 0.0f, 2600, 1600, 2600, 900, 900, 500, DBDColor(120, 0, 210), 3, 0.05f, 30.0f, true, 17, DBDSection::Wood);
	}
	// Kneeling Grove: one enormous tree, alone
	if (NearVeil(Bounds, GroveX(), 300, 60))
	{
		GreatTree(B, GroundAt(M(GroveX() + 30.0f), M(322)), 8800.0f, 640.0f, 42, true);
	}
	// Canopy Walk: root bridges at 30 m between the great trees
	if (NearVeil(Bounds, 0, 700, 400))
	{
		for (int32 i = 0; i < 14; ++i)
		{
			FDBDRng R(i, 9, Seed + 51);
			const float X0 = -800 + i * 120.0f, X1 = X0 + 120.0f;
			const float Y0 = 700 + 40 * FMath::Sin(i * 0.9f), Y1 = 700 + 40 * FMath::Sin((i + 1) * 0.9f);
			const FVector A(M(X0), M(Y0), M(30.0f + HeightM(X0, Y0)));
			const FVector Bp(M(X1), M(Y1), M(30.0f + HeightM(X1, Y1)));
			B.Strut(DBDSection::Wood, A, Bp, 90, 90, 7, DBDColor(170, 0, 90), i);
			B.BoxYaw(DBDSection::Wood, (A + Bp) * 0.5f + FVector(0, 0, 60), FVector(6000, 160, 20), FMath::RadiansToDegrees(FMath::Atan2(Bp.Y - A.Y, Bp.X - A.X)), DBDColor(160, 0, 90), 0.02f, i);
			B.Column(A - FVector(0, 0, 0), 3200, 220, DBDColor(150, 0, 100), 700 + i, 0.0f, false, false);
		}
	}
	// Spore Marsh: glowing pools
	if (NearVeil(Bounds, 900, 900, 260))
	{
		for (int32 i = 0; i < 20; ++i)
		{
			FDBDRng R(i, 2, Seed + 61);
			const float Xm = 900 + R.Range(-230, 230), Ym = 900 + R.Range(-230, 230);
			B.Cylinder(DBDSection::Water, FVector(M(Xm), M(Ym), M(HeightM(Xm, Ym) + 0.2f)), R.Range(600, 1900), R.Range(600, 1900), 6, 16, DBDColor(255, 0, 0), true);
		}
	}
}

void FVeilwood::BuildBeacon(FDBDMeshBuilder& B) const
{
	// The Lantern Titan's pale crown is visible from anywhere in the forest.
	const FVector Top(M(300), 0, M(HeightM(300.0f, 0.0f) + 96.0f));
	B.Ellipsoid(DBDSection::Glow, Top + FVector(0, 0, 900), FVector(4200, 4200, 1300), FQuat::Identity, 14, 8, DBDColor(255, 255, 0), 0.1f, 5);
	B.Cylinder(DBDSection::Glow, Top - FVector(0, 0, 5000), 260, 120, 6200, 8, DBDColor(255, 255, 0), false);
}

TSharedRef<FDBDRegionDef> DBDMakeVeilwood()
{
	return MakeShared<FVeilwood>();
}
