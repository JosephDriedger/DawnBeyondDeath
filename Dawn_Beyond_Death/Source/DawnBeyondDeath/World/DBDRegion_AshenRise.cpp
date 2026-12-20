#include "World/DBDRegionDef.h"
#include "World/DBDNoise.h"

using namespace DBDWorld;
using DBDNoise::SmoothStep;

FColor FDBDRegionDef::TerrainColour(float X, float Y, float Z, const FVector& Normal) const
{
	const float Rock = FMath::Clamp((1.0f - Normal.Z) * 3.0f, 0.0f, 1.0f);
	return FColor(static_cast<uint8>(Rock * 255), 0, 0, 255);
}

void FDBDRegionDef::MaterialPaths(TArray<FString>& Out) const
{
	Out.Init(FString(), DBDSection::Count);
}

namespace
{
	/** ASHEN RISE - "the world mid-collapse" (WORLDS.md section 1). All authoring in metres. */
	class FAshenRise final : public FDBDRegionDef
	{
	public:
		FAshenRise()
		{
			Id = TEXT("AshenRise");
			DisplayName = NSLOCTEXT("DBDRegion", "AshenRise", "Ashen Rise");
			ThisLevel = TEXT("Lvl_AshenRise");
			Seed = 1701;
			HalfExtent = FVector2D(M(1600), M(1600));
			PlayerStart = M2(0, -1400);
			PlayerStartYaw = 90.0f;      // faces north (+Y)
			AmbientDrain = 0.0012f;
			bCatastrophe = true;         // the city is still falling (WASTELAND.md §4)
			DarknessDrain = 0.003f;

			// Shrines (S1..S6)
			Shrines = {
				// He wakes in its glow (GraceRadius 8 m): the Light he wakes with fills while he rises, which is how a
				// player first learns what a shrine is for - and a death before he has knelt anywhere returns him here.
				// West of him, so its ring of columns stands beside him and not between him and the camera.
				{TEXT("AR_S1_Crater"), M2(-7, -1400)},
				{TEXT("AR_S2_EchoAlcove"), M2(-700, -950)},
				{TEXT("AR_S3_Undercroft"), M2(-600, -350)},
				{TEXT("AR_S4_ColossusWing"), M2(760, -60)},
				{TEXT("AR_S5_EmberPlaza"), M2(EmberX() + 14.0f, EmberY + 26.0f)},     // in the fountain plaza, 20 m off the road
				{TEXT("AR_S6_HollowGrove"), M2(-400, 930)},
				{TEXT("AR_S7_Road"), M2(60, -20)},
				{TEXT("AR_S8_Watchtower"), M2(650, -880)},
			};
			// Lurker nests (WORLDS.md 1.7)
			auto Nest = [this](float X, float Y, int32 N) { Nests.Add({M2(X, Y), N}); };
			Nest(-700, -1150, 3); Nest(200, -1200, 3); Nest(900, -1100, 4);                      // Ash Steps x3
			Nest(-180, -560, 5); Nest(150, -520, 5); Nest(-60, -640, 4); Nest(110, -430, 4); Nest(-200, -450, 4);   // Colonnade x5
			Nest(-500, -290, 3); Nest(-100, -310, 3); Nest(250, -300, 3); Nest(-800, -290, 3);   // Aqueduct floor x4
			Nest(-620, -360, 3); Nest(-560, -330, 3); Nest(-650, -320, 3);                       // Undercroft x3
			for (int32 i = 0; i < 8; ++i)                                                        // packs in the western ruins (where the Ember Quarter stood before it moved to the road)
			{
				Nest(-1250 + (i % 4) * 110, 250 + (i / 4) * 320, 4);
			}
			Nest(600, 450, 4); Nest(900, 700, 4); Nest(1200, 500, 4); Nest(700, 800, 4); Nest(1000, 300, 4);      // Cinder Fields
			Nest(-520, 830, 2); Nest(-280, 1010, 2);                                             // Hollow Grove edges
			Nest(-300, 100, 3); Nest(400, -700, 3); Nest(-900, 700, 3);                          // roaming packs

			Gates.Add({M2(0, 1560), 90.0f, TEXT("/Game/Maps/Regions/Lvl_Veilwood"), M(28)});

			// WORLDS.md 1.3 D / STORY.md Scene 4 - the sealed passage in the Colonnade's north wall, on the road. It opens
			// after his first death here, or as he comes to it: the road is never shut. (The wall it closes is
			// FAshenRise::Colonnade.)
			Seals.Add({M2(RoadX(SealY), SealY), 0.0f, FVector(760.0f, 180.0f, 560.0f), TEXT("Ash.PassageOpened"), M(35)});
			// WORLDS.md 1.3 K / STORY.md Scene 5 - the rubble choking the Debris Arch settles as the light comes down on it (Grace 1,
			// 30 m): the lane the road takes through it is one block that sinks; the rest of the rubble stays (FAshenRise::DebrisArch).
			Seals.Add({M2(RoadX(DebrisArchY), DebrisArchY), 0.0f, FVector(700.0f, 650.0f, 380.0f), TEXT("Ash.ArchOpened"), M(32)});

			// STORY.md Scene 3 - Soren watches from the ridge as Auren crosses the Cinder Fields' western edge
			SorenScenes.Add({TEXT("Ash.SorenWatches"), M2(RoadX(560.0f), 560), M(35), M2(1100, 800), 35.0f});

			// STORY.md Scene 5 - light descends on the Debris Arch as Auren approaches, and gives him
			// Beam (FINALE.md §2) just before Veilwood's first Corrupt. Proximity, not first death, so a
			// player who never dies still receives it - the arch sits on the only road to the gate.
			// SOREN.md 3.1 - the lantern, cold, a few steps from where Auren wakes and facing the way out
			KeepsakeLanterns.Add({M2(2.5, -1398.5), false, 90.0f});

			// SOREN.md 3.1 - two sets of prints leading north from the crater; the smaller set stops, the larger goes on
			KeepsakeLanterns.Add({M2(-6, -1384), false, 90.0f, EDBDKeepsake::Footprints});
			// "Behind me": a stele on the way out, the two Angels in relief, one a half-step in front
			KeepsakeLanterns.Add({M2(-34, -1322), false, -90.0f, EDBDKeepsake::WingRelief});

			// SOREN.md 3.1 - his post on the ridge: a bench-stone worn on one side. He chose this place to stand.
			KeepsakeLanterns.Add({M2(1097, 797.5f), false, 35.0f, EDBDKeepsake::PostStone});

			// SOREN.md beat B (Laughing): the Ember Quarter fountain plaza, when it was a street of lit windows. The Quarter
			// stands on the Processional Way (STORYPATH.md 3.1): the trigger spans the road where it crosses the plaza, so
			// everyone who walks the road sees him laugh, a minute before he is a figure on the ridge.
			MemoryVignettes.Add({TEXT("Ash.MemLaughing"), TEXT("Laughing"), M2(RoadX(EmberY) - 6.0f, EmberY), M(30), 0.0f, FVector2D(M(4), 0.0f)});

			GraceEvents.Add({TEXT("Ash.Grace1"), M2(0, 1250), EGraceTriggerCondition::PlayerProximity, M(30), 0.25f,
			                 NAME_None, EDBDAbility::Beam});

			// The Processional Way north from the crater, through the arch pass (Grace 1, the Beam) to the gate.
			for (float Y = -1380.0f; Y < 1550.0f; Y += 40.0f) Route.Add(M2(RoadX(Y), Y));
			Route.Add(M2(0, 1560));

			// AMBUSHES.md - the dark rises on the road. Lurkers only: no Corrupts in Ashen Rise (WORLDS.md 0.7), and no Beam to
			// purify one with until the Debris Arch.
			auto Ambush = [this](const TCHAR* AmbushId, const FText& AmbushName, float Y, TArray<FDBDAmbushWave> Waves)
			{
				Ambushes.Add({FName(AmbushId), AmbushName, M2(RoadX(Y), Y), MoveTemp(Waves)});
			};
			Ambush(TEXT("Ash1"), NSLOCTEXT("DBDAmbush", "Ash1", "The Ash Steps"), -1100.0f, {{3}});
			Ambush(TEXT("Ash2"), NSLOCTEXT("DBDAmbush", "Ash2", "Before the Colonnade"), -650.0f, {{4}, {4}});
			Ambush(TEXT("Ash3"), NSLOCTEXT("DBDAmbush", "Ash3", "The Aqueduct Floor"), -150.0f, {{4}, {4}});
			Ambush(TEXT("Ash4"), NSLOCTEXT("DBDAmbush", "Ash4", "The Ember Quarter"), 330.0f, {{4}, {4}, {3}});
			Ambush(TEXT("Ash5"), NSLOCTEXT("DBDAmbush", "Ash5", "Below the Gate of Ash"), 1430.0f, {{5}, {5}});

			Objectives = {
				{NSLOCTEXT("DBDObjective", "AshLeave", "Leave the crater"),
				 NSLOCTEXT("DBDObjective", "AshLeaveDetail", "Follow the Processional Way north, to the Colonnade."),
				 M2(RoadX(SealY), SealY), TEXT("Ash.PassageOpened")},
				{NSLOCTEXT("DBDObjective", "AshQuarter", "Go on into the burning city"),
				 NSLOCTEXT("DBDObjective", "AshQuarterDetail", "The road runs north through the Ember Quarter."),
				 M2(RoadX(EmberY), EmberY), TEXT("Ash.MemLaughing"), M(40)},
				{NSLOCTEXT("DBDObjective", "AshArch", "Climb to the Debris Arch"),
				 NSLOCTEXT("DBDObjective", "AshArchDetail", "The road climbs on north, out of the city."),
				 M2(RoadX(DebrisArchY), DebrisArchY), TEXT("Ash.ArchOpened")},
				{NSLOCTEXT("DBDObjective", "AshGate", "Pass the Gate of Ash"),
				 NSLOCTEXT("DBDObjective", "AshGateDetail", "Beyond it, the Veilwood."),
				 M2(0, 1560), NAME_None},
			};
		}

		// ── the road ─────────────────────────────────────────────────────────
		/** The Processional Way's line (m). Past the Debris Arch it straightens onto x = 0, through the Gate of Ash to the gate itself:
		 *  it used to pass the gate 33 m off, outside its trigger. */
		static float RoadX(float Y) { return (38.0f * FMath::Sin(Y / 380.0f) + 16.0f * FMath::Sin(Y / 140.0f + 1.3f)) * (1.0f - SmoothStep(1290.0f, 1440.0f, Y)); }
		/** The Colonnade's north wall, and the sealed arch in it on the road (m). */
		static constexpr float SealY = -458.0f;
		/** The Debris Arch over the road, choked with rubble until Grace 1 (m). */
		static constexpr float DebrisArchY = 1250.0f;
		/** The Ember Quarter (m): the Processional Way is its main street, and its fountain plaza opens on the west side of the
		 *  road (STORYPATH.md 3.1; it stood 1.1 km west of the road, and no one who followed the road saw Soren laugh). */
		static constexpr float EmberY = 430.0f;
		static float EmberX() { return RoadX(EmberY) - 34.0f; }
		static float EmberDist(float Xm, float Ym) { return FMath::Sqrt(FMath::Square(Xm - EmberX()) + FMath::Square(Ym - EmberY)); }

		static float Slope(float Y)
		{
			const float T = SmoothStep(-1450.0f, 1480.0f, Y);
			return -6.0f + 78.0f * FMath::Pow(T, 1.15f) + 85.0f * SmoothStep(1440.0f, 1620.0f, Y);
		}

		float HeightM(float X, float Y) const
		{
			const float Sl = Slope(Y);
			const float Rd = RoadX(Y);
			const float Dist = FMath::Abs(X - Rd);
			const float Open = SmoothStep(20.0f, 260.0f, Dist);
			float H = Sl;
			H += (DBDNoise::Ridged2D(X / 170.0f, Y / 230.0f, Seed, 4) * 11.0f + DBDNoise::Fbm2D(X / 520.0f, Y / 520.0f, Seed + 7, 4) * 22.0f) * (0.15f + 0.85f * Open);
			H += DBDNoise::Fbm2D(X / 1400.0f, Y / 1400.0f, Seed + 19, 3) * 45.0f * SmoothStep(400.0f, 1300.0f, FMath::Abs(X));
			H += DBDNoise::Fbm2D(X / 38.0f, Y / 38.0f, Seed + 3, 3) * 0.35f;

			// A - Resurrection Crater
			{
				const float R = FMath::Sqrt(FMath::Square(X) + FMath::Square(Y + 1400.0f));
				H -= 13.0f * (1.0f - SmoothStep(0.0f, 72.0f, R));
				H += 5.0f * FMath::Exp(-FMath::Square((R - 94.0f) / 22.0f));
				const float Flat = 1.0f - SmoothStep(18.0f, 44.0f, R);
				H = FMath::Lerp(H, Sl - 13.0f, Flat);
			}
			// D - Broken Colonnade court (flat plateau)
			{
				const float Q = FMath::Max(FMath::Abs(X) / 130.0f, FMath::Abs(Y + 550.0f) / 105.0f);
				H = FMath::Lerp(H, Slope(-550.0f) + 0.5f, 1.0f - SmoothStep(1.0f, 1.55f, Q));
			}
			// E - Sunken Aqueduct ravine
			{
				const float Yc = -300.0f + 30.0f * FMath::Sin(X / 210.0f);
				const float Mask = SmoothStep(-1000.0f, -880.0f, X) * (1.0f - SmoothStep(520.0f, 640.0f, X));
				const float D = FMath::Abs(Y - Yc);
				H -= 26.0f * (1.0f - SmoothStep(18.0f, 58.0f, D)) * Mask;
			}
			// G - ash sea around the Fallen Colossus
			{
				const float R = FMath::Sqrt(FMath::Square(X - 700.0f) + FMath::Square(Y + 100.0f));
				const float Sea = Slope(Y) - 4.0f + DBDNoise::Fbm2D(X / 90.0f, Y / 90.0f, Seed + 31, 3) * 2.0f;
				H = FMath::Lerp(H, Sea, 1.0f - SmoothStep(170.0f, 330.0f, R));
			}
			// H - Ember Quarter district: level across, climbing with the road it stands on
			{
				const float R = EmberDist(X, Y);
				H = FMath::Lerp(H, Slope(Y) - 1.0f, 1.0f - SmoothStep(170.0f, 260.0f, R));
			}
			// I - Cinder Fields (glassed plain) and Soren's Ridge
			{
				const float Q = FMath::Sqrt(FMath::Square((X - 850.0f) / 520.0f) + FMath::Square((Y - 600.0f) / 330.0f));
				const float Glass = Slope(Y) + DBDNoise::Fbm2D(X / 60.0f, Y / 60.0f, Seed + 41, 3) * 1.2f;
				H = FMath::Lerp(H, Glass, 1.0f - SmoothStep(0.6f, 1.05f, Q));
				H += 78.0f * FMath::Exp(-FMath::Square((X - 1180.0f) / 120.0f) - FMath::Square((Y - 800.0f) / 320.0f));
			}
			// J - Hollow Grove basin
			{
				const float R = FMath::Sqrt(FMath::Square(X + 400.0f) + FMath::Square(Y - 900.0f));
				H -= 5.0f * (1.0f - SmoothStep(10.0f, 150.0f, R));
			}
			// K - Debris Arch pass: canyon walls close in on the road
			{
				const float Bump = SmoothStep(1080.0f, 1180.0f, Y) * (1.0f - SmoothStep(1330.0f, 1440.0f, Y));
				H += 48.0f * SmoothStep(60.0f, 150.0f, Dist) * Bump;
			}
			// escarpment edges of the region
			H += 70.0f * SmoothStep(1450.0f, 1620.0f, FMath::Abs(X));
			H += 55.0f * (1.0f - SmoothStep(-1620.0f, -1470.0f, Y));

			// the road wins over everything: a graded, gently undulating ribbon
			const float RoadH = Sl + 1.2f * DBDNoise::Fbm2D(Y / 260.0f, 3.0f, Seed + 51, 2);
			const float T = SmoothStep(8.5f, 44.0f, Dist);
			const float Ramp = SmoothStep(-1420.0f, -1320.0f, Y);    // the crater floor is its own flat until the road climbs out
			const float RoadBlend = 1.0f - T;
			H = FMath::Lerp(H, RoadH, RoadBlend * Ramp);
			return H;
		}

		virtual float Height(float X, float Y) const override { return HeightM(X / 100.0f, Y / 100.0f) * 100.0f; }

		/** Paved areas (road, plazas, court floors) -> vertex colour G */
		float PavedMask(float Xm, float Ym) const
		{
			float P = 1.0f - SmoothStep(4.6f, 6.4f, FMath::Abs(Xm - RoadX(Ym)));
			P = FMath::Max(P, (1.0f - SmoothStep(38.0f, 58.0f, FMath::Sqrt(FMath::Square(Xm) + FMath::Square(Ym + 1400.0f)))));        // crater ring
			P = FMath::Max(P, 1.0f - SmoothStep(0.85f, 1.0f, FMath::Max(FMath::Abs(Xm) / 118.0f, FMath::Abs(Ym + 550.0f) / 92.0f)));     // colonnade court
			P = FMath::Max(P, 1.0f - SmoothStep(30.0f, 46.0f, EmberDist(Xm, Ym)));   // fountain plaza
			return P;
		}

		float EmberMask(float Xm, float Ym) const
		{
			float Zone = 0.0f;
			Zone = FMath::Max(Zone, 1.0f - SmoothStep(0.5f, 1.0f, FMath::Sqrt(FMath::Square((Xm - 850.0f) / 520.0f) + FMath::Square((Ym - 600.0f) / 330.0f))));
			Zone = FMath::Max(Zone, 0.75f * (1.0f - SmoothStep(120.0f, 300.0f, FMath::Sqrt(FMath::Square(Xm - 700.0f) + FMath::Square(Ym + 100.0f)))));
			Zone = FMath::Max(Zone, 0.5f * (1.0f - SmoothStep(150.0f, 280.0f, EmberDist(Xm, Ym))));
			Zone = FMath::Max(Zone, 0.35f * SmoothStep(700.0f, 1500.0f, Ym));
			const float Crack = FMath::Max(0.0f, DBDNoise::Ridged2D(Xm / 22.0f, Ym / 22.0f, Seed + 61, 3) - 0.62f) * 3.2f;
			return FMath::Clamp(Crack * Zone, 0.0f, 1.0f);
		}

		virtual FColor TerrainColour(float X, float Y, float Z, const FVector& Normal) const override
		{
			const float Xm = X / 100.0f, Ym = Y / 100.0f;
			const float Rock = FMath::Clamp((1.0f - Normal.Z) * 3.4f + 0.18f * DBDNoise::Fbm2D(Xm / 7.0f, Ym / 7.0f, Seed + 71, 2), 0.0f, 1.0f);
			const float Road = PavedMask(Xm, Ym);
			const float Ember = EmberMask(Xm, Ym);
			return FColor(static_cast<uint8>(Rock * 255), static_cast<uint8>(Road * 255), static_cast<uint8>(Ember * 255), 255);
		}

		virtual FDBDAtmosphere Atmosphere() const override
		{
			FDBDAtmosphere A;
			A.SkyZenith = FLinearColor(0.0015f, 0.0018f, 0.0045f);
			A.SkyHorizon = FLinearColor(0.018f, 0.013f, 0.02f);
			A.SkyGround = FLinearColor(0.004f, 0.004f, 0.007f);
			A.GlowColor = FLinearColor(1.0f, 0.24f, 0.05f);
			A.GlowDirection = FVector(0.0f, 1.0f, 0.045f);
			A.GlowPower = 60.0f;
			A.GlowStrength = 5.0f;
			A.FogColor = FLinearColor(0.055f, 0.05f, 0.065f);
			A.FogDensity = 0.0055f;
			A.FogHeightFalloff = 0.0045f;
			A.FogStartDistance = 400.0f;
			A.SunColor = FLinearColor(0.52f, 0.62f, 1.0f);
			A.SunIntensity = 3.5f;
			A.SunRotation = FRotator(-32.0f, 40.0f, 0.0f);
			A.SkyLightColor = FLinearColor(0.16f, 0.17f, 0.26f);
			A.SkyLightIntensity = 2.2f;
			A.FillColor = FLinearColor(1.0f, 0.5f, 0.24f);
			A.FillIntensity = 2.0f;
			A.FillRotation = FRotator(-14.0f, 270.0f, 0.0f);
			A.ParticleColor = FLinearColor(0.78f, 0.72f, 0.7f);
			A.ParticleCount = 900;
			A.ParticleFall = 70.0f;
			return A;
		}

		virtual void MaterialPaths(TArray<FString>& Out) const override
		{
			Out = {TEXT("/Game/World/Materials/MI_Ash_Terrain"), TEXT("/Game/World/Materials/MI_Ash_Stone"), TEXT("/Game/World/Materials/MI_Ash_DarkStone"),
			       TEXT("/Game/World/Materials/MI_Ash_Wood"), TEXT("/Game/World/Materials/MI_Ash_Ember"), TEXT("/Game/World/Materials/MI_Ash_Statue"),
			       TEXT("/Game/World/Materials/MI_Ash_Water"), TEXT("/Game/World/Materials/MI_Ash_Beam")};
		}

		// ── density maps ────────────────────────────────────────────────────
		float RuinDensity(float Xm, float Ym) const
		{
			float D = 0.18f + 0.25f * (DBDNoise::Fbm2D(Xm / 140.0f, Ym / 140.0f, Seed + 81, 3) * 0.5f + 0.5f);
			D += 0.9f * (1.0f - SmoothStep(60.0f, 300.0f, FMath::Abs(Xm - RoadX(Ym))));
			D += 1.2f * (1.0f - SmoothStep(150.0f, 330.0f, EmberDist(Xm, Ym)));
			D += 0.8f * (1.0f - SmoothStep(80.0f, 300.0f, FMath::Sqrt(FMath::Square(Xm) + FMath::Square(Ym))));
			return D;
		}

		float TreeDensity(float Xm, float Ym) const
		{
			float D = 0.0f;
			D = FMath::Max(D, SmoothStep(-1350.0f, -1180.0f, Ym) * (1.0f - SmoothStep(-950.0f, -800.0f, Ym)));        // Ash Steps
			D = FMath::Max(D, 1.4f * (1.0f - SmoothStep(80.0f, 260.0f, FMath::Sqrt(FMath::Square(Xm + 400.0f) + FMath::Square(Ym - 900.0f)))));   // Hollow Grove
			return D * (0.35f + 0.65f * (DBDNoise::Fbm2D(Xm / 120.0f, Ym / 120.0f, Seed + 91, 2) * 0.5f + 0.5f));
		}

		virtual void BuildChunk(const FIntPoint& Coord, const FBox2D& Bounds, FDBDMeshBuilder& B) const override;
		virtual void BuildBeacon(FDBDMeshBuilder& B) const override;

	private:
		void Landmarks(const FBox2D& Bounds, FDBDMeshBuilder& B) const;
		void City(const FBox2D& Bounds, FDBDMeshBuilder& B) const;
		float CityDensity(float Xm, float Ym) const;
		void Scatter(const FIntPoint& Coord, const FBox2D& Bounds, FDBDMeshBuilder& B) const;
		void RoadStatues(const FBox2D& Bounds, FDBDMeshBuilder& B) const;
		void Colonnade(FDBDMeshBuilder& B) const;
		void Aqueduct(FDBDMeshBuilder& B) const;
		void Colossus(FDBDMeshBuilder& B) const;
		void EmberQuarter(FDBDMeshBuilder& B) const;
		void Crater(FDBDMeshBuilder& B) const;
		void HollowGrove(FDBDMeshBuilder& B) const;
		void DebrisArch(FDBDMeshBuilder& B) const;
		void GateOfAsh(FDBDMeshBuilder& B) const;
		void Watchtower(FDBDMeshBuilder& B) const;
		void CinderObelisks(FDBDMeshBuilder& B) const;
		void EchoAlcove(FDBDMeshBuilder& B) const;
		void ShrineDressing(FDBDMeshBuilder& B) const;
	};

	bool NearAsh(const FBox2D& Bounds, float Xm, float Ym, float Rm)
	{
		const float X = Xm * 100.0f, Y = Ym * 100.0f, R = Rm * 100.0f;
		return X + R >= Bounds.Min.X && X - R <= Bounds.Max.X && Y + R >= Bounds.Min.Y && Y - R <= Bounds.Max.Y;
	}

	FColor Stone(FDBDRng& R, uint8 Glow = 0) { return DBDColor(static_cast<uint8>(R.Range(60, 200)), Glow, static_cast<uint8>(R.Range(0, 90))); }
}

// ─────────────────────────────────────────────────────────────────────────────
void FAshenRise::BuildChunk(const FIntPoint& Coord, const FBox2D& Bounds, FDBDMeshBuilder& B) const
{
	Scatter(Coord, Bounds, B);
	Landmarks(Bounds, B);
	RoadStatues(Bounds, B);
	City(Bounds, B);
}

// ── the city that was (WASTELAND.md) ─────────────────────────────────────────
float FAshenRise::CityDensity(float Xm, float Ym) const
{
	auto Outside = [](float R, float Inner, float Outer) { return SmoothStep(Inner, Outer, R); };
	auto Dist = [](float X, float Y, float Cx, float Cy) { return FMath::Sqrt(FMath::Square(X - Cx) + FMath::Square(Y - Cy)); };

	// districts: dense blocks and thinner ones, everywhere the land is not something else
	float D = 0.45f + 0.55f * (DBDNoise::Fbm2D(Xm / 320.0f, Ym / 320.0f, Seed + 101, 3) * 0.5f + 0.5f);
	D *= Outside(FMath::Abs(Xm - RoadX(Ym)), 30.0f, 70.0f);                   // the Processional Way stays open
	D *= Outside(Dist(Xm, Ym, 0.0f, -1400.0f), 150.0f, 230.0f);               // the crater where he wakes
	D *= Outside(Dist(Xm, Ym, 700.0f, -100.0f), 300.0f, 380.0f);              // the ash sea round the Colossus
	D *= Outside(EmberDist(Xm, Ym), 250.0f, 300.0f);                          // the Ember Quarter has its own streets
	D *= Outside(Dist(Xm, Ym, -400.0f, 900.0f), 170.0f, 230.0f);              // the Hollow Grove
	D *= Outside(FMath::Max(FMath::Abs(Xm) / 130.0f, FMath::Abs(Ym + 550.0f) / 105.0f), 1.5f, 1.9f);   // the Colonnade court
	{
		const float Yc = -300.0f + 30.0f * FMath::Sin(Xm / 210.0f);                                     // the Aqueduct ravine
		if (Xm > -1000.0f && Xm < 640.0f) D *= Outside(FMath::Abs(Ym - Yc), 60.0f, 90.0f);
	}
	// the Cinder Fields were the blast: only stumps there
	const float Glass = FMath::Sqrt(FMath::Square((Xm - 850.0f) / 520.0f) + FMath::Square((Ym - 600.0f) / 330.0f));
	D *= 0.25f + 0.75f * Outside(Glass, 0.8f, 1.1f);
	if (Ym > 1060.0f) D *= 1.0f - SmoothStep(1060.0f, 1120.0f, Ym) * (1.0f - Outside(FMath::Abs(Xm - RoadX(Ym)), 170.0f, 230.0f));   // the arch pass
	D *= 1.0f - SmoothStep(1400.0f, 1460.0f, FMath::Abs(Xm));                 // the escarpments
	D *= SmoothStep(-1480.0f, -1420.0f, Ym) * (1.0f - SmoothStep(1440.0f, 1480.0f, Ym));
	return FMath::Clamp(D, 0.0f, 1.0f);
}

void FAshenRise::City(const FBox2D& Bounds, FDBDMeshBuilder& B) const
{
	// Blocks on a street grid; each cell holds one building (or the heap where one stood). Every chunk the building
	// reaches walks the same cells, so the clip keeps the pieces that fall inside it.
	constexpr float Cell = 46.0f;
	constexpr float Reach = 45.0f;
	const int32 X0 = FMath::FloorToInt((Bounds.Min.X / 100.0f - Reach) / Cell), X1 = FMath::CeilToInt((Bounds.Max.X / 100.0f + Reach) / Cell);
	const int32 Y0 = FMath::FloorToInt((Bounds.Min.Y / 100.0f - Reach) / Cell), Y1 = FMath::CeilToInt((Bounds.Max.Y / 100.0f + Reach) / Cell);
	for (int32 gx = X0; gx <= X1; ++gx)
	{
		for (int32 gy = Y0; gy <= Y1; ++gy)
		{
			FDBDRng R(gx, gy, Seed + 202);
			const float Xm = (gx + 0.5f) * Cell + R.Range(-5.0f, 5.0f);
			const float Ym = (gy + 0.5f) * Cell + R.Range(-5.0f, 5.0f);
			const float Density = CityDensity(Xm, Ym);
			if (NearAuthored(M(Xm), M(Ym), M(28.0f))) continue;
			if (!R.Chance(Density * 0.9f))
			{
				// an empty lot or a street: what fell into it, and now and then something still burning
				if (Density > 0.15f && R.Chance(0.5f))
				{
					const FVector G = FVector(M(Xm), M(Ym), M(HeightM(Xm, Ym)));
					B.RubbleHeap(G, R.Range(250.0f, 700.0f), R.Range(80.0f, 300.0f), DBDColor(static_cast<uint8>(R.Range(50, 120)), 0, 120), gx * 31 + gy * 977);
					if (R.Chance(0.35f))
					{
						B.Ellipsoid(DBDSection::Glow, G + FVector(0, 0, 90), FVector(R.Range(80, 160), R.Range(80, 160), R.Range(60, 140)), FQuat::Identity, 7, 4, DBDColor(255, 255, 0), 0.35f, gx * 13 + gy);
					}
				}
				continue;
			}

			// now and then a tower stands over the blocks: the skyline needs teeth
			const bool bTower = Density > 0.55f && R.Chance(0.12f);
			const float W = bTower ? R.Range(16.0f, 22.0f) : R.Range(14.0f, 30.0f), D = bTower ? R.Range(16.0f, 22.0f) : R.Range(12.0f, 26.0f);
			// Sit it on the lowest corner, so a slope never leaves it floating.
			float Low = HeightM(Xm, Ym);
			for (int32 c = 0; c < 4; ++c) Low = FMath::Min(Low, HeightM(Xm + ((c & 1) ? W : -W) * 0.5f, Ym + ((c & 2) ? D : -D) * 0.5f));
			const FColor Col = DBDColor(static_cast<uint8>(R.Range(60, 150)), static_cast<uint8>(R.Chance(0.2f) ? R.Range(40, 120) : 0), static_cast<uint8>(R.Range(60, 150)));

			if (!bTower && R.Chance(0.18f))
			{
				B.RubbleHeap(FVector(M(Xm), M(Ym), M(Low)), M(FMath::Max(W, D) * 0.6f), R.Range(300.0f, 900.0f), Col, gx * 7919 + gy * 104729);
				continue;
			}
			FDBDRuinSpec Ruin;
			Ruin.Base = FVector(M(Xm), M(Ym), M(Low) - 60.0f);
			Ruin.Yaw = R.Range(-4.0f, 4.0f) + (R.Chance(0.5f) ? 90.0f : 0.0f);
			Ruin.Width = M(W);
			Ruin.Depth = M(D);
			// taller away from the road and in the dense districts: a broken skyline either side of the Way
			Ruin.Floors = bTower ? R.Int(14, 24) : 2 + R.Int(0, 3) + FMath::RoundToInt(Density * R.Range(2.0f, 9.0f));
			Ruin.FloorHeight = R.Range(340.0f, 420.0f);
			Ruin.Damage = R.Range(0.3f, 0.95f);
			if (R.Chance(bTower ? 0.3f : 0.12f))
			{
				Ruin.LeanDeg = R.Range(5.0f, 16.0f);
				Ruin.LeanDir = R.Range(0.0f, 360.0f);
			}
			Ruin.Burning = R.Chance(0.4f) ? R.Range(0.05f, 0.3f) : 0.0f;
			Ruin.Col = Col;
			Ruin.Seed = static_cast<uint32>(gx * 92821 + gy * 68917 + Seed);
			B.RuinedBuilding(Ruin);
			// the worst of the fires send smoke up over the city
			if (Ruin.Burning > 0.15f && R.Chance(0.45f))
			{
				B.SmokeColumn(Ruin.Base + FVector(0, 0, Ruin.Floors * Ruin.FloorHeight * (1.0f - Ruin.Damage * 0.5f)), R.Range(5000.0f, 11000.0f), R.Range(650.0f, 1100.0f), Ruin.Seed + 5);
			}
		}
	}
}

void FAshenRise::Scatter(const FIntPoint& Coord, const FBox2D& Bounds, FDBDMeshBuilder& B) const
{
	FDBDRng R(Coord.X, Coord.Y, Seed);
	const FVector2D Size = Bounds.GetSize();
	auto Pick = [&]() { return FVector2D(Bounds.Min.X + R.Float() * Size.X, Bounds.Min.Y + R.Float() * Size.Y); };
	auto OffRoad = [&](const FVector2D& P, float Clear) { return FMath::Abs(P.X / 100.0f - RoadX(P.Y / 100.0f)) > Clear; };

	// rocks and boulders
	const int32 Rocks = 30 + R.Int(0, 12);
	for (int32 i = 0; i < Rocks; ++i)
	{
		const FVector2D P = Pick();
		if (!OffRoad(P, 6.5f) && R.Chance(0.85f)) continue;
		const float Big = R.Chance(0.06f) ? R.Range(3.0f, 6.0f) : 1.0f;
		B.Rock(GroundAt(P.X, P.Y, -10.0f), R.Range(35.0f, 130.0f) * Big, Stone(R), Coord.X * 733 + Coord.Y * 191 + i);
	}
	// dead trees
	{
		const float Td = TreeDensity(Bounds.GetCenter().X / 100.0f, Bounds.GetCenter().Y / 100.0f);
		const int32 Trees = FMath::RoundToInt(Td * 8.0f * R.Range(0.5f, 1.3f));
		for (int32 i = 0; i < Trees; ++i)
		{
			const FVector2D P = Pick();
			if (!OffRoad(P, 9.0f)) continue;
			B.DeadTree(GroundAt(P.X, P.Y), R.Range(500.0f, 1100.0f), R.Range(18.0f, 34.0f), Coord.X * 911 + Coord.Y * 313 + i, DBDColor(200, 0, 20), 3);
		}
	}
	// ruin fragments: broken columns, walls, arch stubs, block piles
	{
		const float Rd = RuinDensity(Bounds.GetCenter().X / 100.0f, Bounds.GetCenter().Y / 100.0f);
		const int32 N = FMath::RoundToInt(Rd * 7.0f * R.Range(0.6f, 1.3f));
		for (int32 i = 0; i < N; ++i)
		{
			const FVector2D P = Pick();
			if (!OffRoad(P, 7.5f)) continue;
			const uint32 S = Coord.X * 4001 + Coord.Y * 7919 + i * 31;
			const FVector G = GroundAt(P.X, P.Y);
			const float Roll = R.Float();
			if (Roll < 0.45f)
			{
				B.Column(G, R.Range(500.0f, 2200.0f), R.Range(70.0f, 140.0f), Stone(R), S, R.Range(0.0f, 0.95f), R.Chance(0.3f), true, R.Range(-6.0f, 6.0f));
			}
			else if (Roll < 0.7f)
			{
				const FVector2D Q = P + FVector2D::UnitVector * 0 + FVector2D(R.Range(-600.0f, 600.0f), R.Range(-600.0f, 600.0f));
				B.Wall(G, GroundAt(Q.X, Q.Y), R.Range(300.0f, 900.0f), R.Range(80.0f, 160.0f), Stone(R), S, 0.7f, DBDSection::DarkStone);
			}
			else if (Roll < 0.82f)
			{
				B.Arch(G, R.Range(0.0f, 360.0f), R.Range(500.0f, 900.0f), R.Range(300.0f, 500.0f), R.Range(500.0f, 1400.0f), 180.0f, 300.0f, 160.0f, Stone(R), S,
				       R.Range(0.2f, 0.6f), 60.0f, false, 11, DBDSection::DarkStone);
			}
			else
			{
				for (int32 k = 0; k < 6; ++k)
				{
					B.BoxYaw(DBDSection::DarkStone, G + FVector(R.Range(-260, 260), R.Range(-260, 260), R.Range(20, 120)),
					         FVector(R.Range(50, 140), R.Range(40, 110), R.Range(30, 80)), R.Range(0, 360), Stone(R), 0.12f, S + k);
				}
			}
		}
	}
	// ember cracks (Glow section): thin glowing strips lying on the ground
	{
		const FVector2D C = Bounds.GetCenter();
		const float Em = EmberMask(C.X / 100.0f, C.Y / 100.0f) + 0.1f;
		const int32 Cracks = FMath::RoundToInt(Em * 14.0f);
		for (int32 i = 0; i < Cracks; ++i)
		{
			const FVector2D P = Pick();
			const float Ang = R.Range(0, 2 * PI);
			const float Len = R.Range(300.0f, 1100.0f);
			FVector Prev = GroundAt(P.X, P.Y, 6.0f);
			for (int32 k = 1; k <= 4; ++k)
			{
				const float A2 = Ang + R.Range(-0.5f, 0.5f);
				const FVector2D Q = P + FVector2D(FMath::Cos(A2), FMath::Sin(A2)) * Len * k / 4.0f;
				const FVector Next = GroundAt(Q.X, Q.Y, 6.0f);
				const FVector Dir = (Next - Prev).GetSafeNormal2D();
				const FVector Side = FVector(-Dir.Y, Dir.X, 0) * R.Range(8.0f, 24.0f);
				B.Quad(DBDSection::Glow, Prev - Side, Next - Side, Next + Side, Prev + Side, DBDColor(255, 255, 0));
				Prev = Next;
			}
		}
	}
	// mid-air masonry: slow fragments of the collapse
	{
		const int32 N = R.Int(1, 4);
		for (int32 i = 0; i < N; ++i)
		{
			const FVector2D P = Pick();
			const FVector G = GroundAt(P.X, P.Y);
			const FVector C = G + FVector(0, 0, R.Range(1400.0f, 4200.0f));
			if (R.Chance(0.5f))
			{
				B.Ellipsoid(DBDSection::DarkStone, C, FVector(R.Range(100, 320), R.Range(100, 320), R.Range(70, 220)), FQuat(FVector(R.Range(-1, 1), R.Range(-1, 1), R.Range(-1, 1)).GetSafeNormal(), R.Range(0, PI)), 7, 5, Stone(R), 0.35f, Coord.X * 17 + Coord.Y * 19 + i);
			}
			else
			{
				B.Box(DBDSection::Stone, C, FVector(R.Range(80, 260), R.Range(80, 260), R.Range(60, 200)), FQuat(FVector(R.Range(-1, 1), R.Range(-1, 1), R.Range(-1, 1)).GetSafeNormal(), R.Range(0, PI)), Stone(R), 0.18f, Coord.X * 23 + i);
			}
		}
	}
}

void FAshenRise::RoadStatues(const FBox2D& Bounds, FDBDMeshBuilder& B) const
{
	// headless angels every 60 m on both sides of the Processional Way; a few toppled, a few missing
	const float YMin = FMath::Max(-1350.0f, Bounds.Min.Y / 100.0f - 5.0f);
	const float YMax = FMath::Min(1400.0f, Bounds.Max.Y / 100.0f + 5.0f);
	for (int32 k = FMath::CeilToInt(YMin / 60.0f); k <= FMath::FloorToInt(YMax / 60.0f); ++k)
	{
		for (int32 Side = -1; Side <= 1; Side += 2)
		{
			FDBDRng R(k, Side, Seed + 5);
			const float Ym = k * 60.0f + R.Range(-4.0f, 4.0f);
			const float Xm = RoadX(Ym) + Side * (7.0f + R.Range(-0.4f, 0.6f));
			if (!NearAsh(Bounds, Xm, Ym, 1.0f)) continue;
			if (Ym > 1140.0f && Ym < 1400.0f) continue;         // the pass is choked with rubble
			const FVector G = GroundAt(Xm * 100, Ym * 100);
			if (R.Chance(0.12f))
			{
				B.Box(DBDSection::Stone, G + FVector(0, 0, 60), FVector(90, 90, 60), FQuat::Identity, DBDColor(120, 0, 40), 0.05f, k);
				continue;                                      // missing statue: only the plinth
			}
			if (R.Chance(0.16f))
			{
				B.Box(DBDSection::Stone, G + FVector(0, 0, 60), FVector(90, 90, 60), FQuat::Identity, DBDColor(120, 0, 40), 0.05f, k);
				B.Statue(G + FVector(Side * 90, 0, 40), Side * 90.0f + R.Range(-30, 30), 520.0f, DBDColor(150, 0, 60), k * 5 + Side, true, R.Int(0, 2));
				continue;
			}
			B.Box(DBDSection::Stone, G + FVector(0, 0, 60), FVector(90, 90, 60), FQuat::Identity, DBDColor(120, 0, 40), 0.05f, k);
			B.Statue(G + FVector(0, 0, 120), (Side < 0 ? 0.0f : 180.0f) + R.Range(-15, 15), 520.0f, DBDColor(150, 0, 60), k * 5 + Side, true, R.Int(0, 2));
		}
	}
	// kerb stones
	for (int32 k = FMath::CeilToInt(YMin / 9.0f); k <= FMath::FloorToInt(YMax / 9.0f); ++k)
	{
		FDBDRng R(k, 77, Seed);
		for (int32 Side = -1; Side <= 1; Side += 2)
		{
			if (!R.Chance(0.55f)) continue;
			const float Ym = k * 9.0f + R.Range(-3, 3);
			const float Xm = RoadX(Ym) + Side * R.Range(4.5f, 5.6f);
			if (!NearAsh(Bounds, Xm, Ym, 1.0f)) continue;
			const FVector G = GroundAt(Xm * 100, Ym * 100);
			B.BoxYaw(DBDSection::DarkStone, G + FVector(0, 0, 15), FVector(R.Range(50, 110), R.Range(40, 80), R.Range(15, 40)), R.Range(0, 360), Stone(R), 0.12f, k * 3 + Side);
		}
	}
}

void FAshenRise::Landmarks(const FBox2D& Bounds, FDBDMeshBuilder& B) const
{
	if (NearAsh(Bounds, 0, -1400, 130)) Crater(B);
	if (NearAsh(Bounds, -700, -950, 45)) EchoAlcove(B);
	if (NearAsh(Bounds, 650, -900, 40)) Watchtower(B);
	if (NearAsh(Bounds, 0, -550, 150)) Colonnade(B);
	if (NearAsh(Bounds, -180, -300, 850)) Aqueduct(B);
	if (NearAsh(Bounds, 700, -100, 320)) Colossus(B);
	if (NearAsh(Bounds, EmberX(), EmberY, 260)) EmberQuarter(B);
	if (NearAsh(Bounds, 850, 600, 560)) CinderObelisks(B);
	if (NearAsh(Bounds, -400, 900, 150)) HollowGrove(B);
	if (NearAsh(Bounds, 0, 1250, 90)) DebrisArch(B);
	if (NearAsh(Bounds, 0, 1500, 90)) GateOfAsh(B);
	ShrineDressing(B);
}

void FAshenRise::BuildBeacon(FDBDMeshBuilder& B) const
{
	// The Ember Spire: a tall broken tower on the far escarpment with an ember glow at its crown.
	const float Xm = 34.0f, Ym = 1700.0f;
	const FVector Base = FVector(M(Xm), M(Ym), M(Slope(1620.0f) + 20.0f));
	FDBDRng R(11, 22, Seed);
	// tapering shaft built as stacked frusta with a leaning, fractured crown
	const int32 Stages = 12;
	float Z = 0.0f;
	for (int32 i = 0; i < Stages; ++i)
	{
		const float T0 = static_cast<float>(i) / Stages;
		const float T1 = static_cast<float>(i + 1) / Stages;
		const float R0 = FMath::Lerp(1500.0f, 620.0f, FMath::Pow(T0, 0.8f));
		const float R1 = FMath::Lerp(1500.0f, 620.0f, FMath::Pow(T1, 0.8f));
		const float H = 2400.0f;
		const FVector Lean = FVector(-T0 * T0 * 900.0f, 0, 0);
		B.Cylinder(DBDSection::DarkStone, Base + FVector(0, 0, Z) + Lean, R0, R1, H, 16, DBDColor(static_cast<uint8>(R.Range(80, 170)), static_cast<uint8>(30 + 200 * T0), 40), false, 0.05f, 100 + i);
		Z += H;
	}
	// fractured crown and the ember fire
	const FVector Top = Base + FVector(-900, 0, Z);
	for (int32 i = 0; i < 9; ++i)
	{
		const float A = 2 * PI * i / 9.0f;
		B.Strut(DBDSection::DarkStone, Top + FVector(FMath::Cos(A) * 500, FMath::Sin(A) * 500, 0), Top + FVector(FMath::Cos(A) * 330, FMath::Sin(A) * 330, R.Range(700, 2100)), 150, 40, 5, DBDColor(120, 90, 40), 200 + i);
	}
	B.Ellipsoid(DBDSection::Glow, Top + FVector(0, 0, 900), FVector(520, 520, 900), FQuat::Identity, 10, 7, DBDColor(255, 255, 0), 0.25f, 999);
	// escarpment ruins flanking the gate, so the beacon has a base
	for (int32 i = 0; i < 14; ++i)
	{
		const float Xr = R.Range(-260.0f, 260.0f);
		const float Yr = R.Range(1600.0f, 1740.0f);
		B.Column(FVector(M(Xr), M(Yr), M(Slope(Yr) + 12.0f)), R.Range(1800.0f, 4200.0f), R.Range(160.0f, 320.0f), DBDColor(100, 60, 30), 300 + i, R.Range(0.1f, 0.9f), false);
	}
}

#include "World/DBDRegion_AshenRise_Landmarks.inl"
