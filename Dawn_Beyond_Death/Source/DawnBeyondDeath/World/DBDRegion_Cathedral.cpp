#include "World/DBDRegionDef.h"
#include "World/DBDNoise.h"

using namespace DBDWorld;
using DBDNoise::SmoothStep;

namespace
{
	/** THE CATHEDRAL OF SILENCE - "the architecture holds the record of the fall" (WORLDS.md section 3). Metres. */
	class FCathedral final : public FDBDRegionDef
	{
	public:
		FCathedral()
		{
			Id = TEXT("Cathedral");
			DisplayName = NSLOCTEXT("DBDRegion", "Cathedral", "The Cathedral of Silence");
			ThisLevel = TEXT("Lvl_CathedralOfSilence");
			Seed = 3303;
			HalfExtent = FVector2D(M(1200), M(1200));
			PlayerStart = M2(1130, 0);
			PlayerStartYaw = 180.0f;              // west, into the cathedral
			AmbientDrain = 0.0014f;
			DarknessDrain = 0.0030f;
			FarTerrainDrop = 900.0f;

			Shrines = {
				{TEXT("CS_S1_Plaza"), M2(1040, 60)},
				{TEXT("CS_S2_CloisterE"), M2(800, 470)},
				{TEXT("CS_S7_Approach"), M2(300, -24)},        // the long walk from the plaza to the choir had no shrine on it: Light ran out in the nave
				{TEXT("CS_S3_Ossuary"), M2(-200, -250)},
				{TEXT("CS_S4_Choir"), M2(-600, 30)},
				{TEXT("CS_S5_BellTower"), M2(350, -500)},
				{TEXT("CS_S6_WestGate"), M2(-1090, 50)},
			};
			auto Nest = [this](float X, float Y, int32 N) { Nests.Add({M2(X, Y), N}); };
			Nest(180, 540, 4); Nest(230, 600, 3); Nest(140, 500, 3);                                      // Weighing Hall
			Nest(-720, -520, 4); Nest(-660, -600, 4); Nest(-760, -570, 3); Nest(-690, -480, 3);           // Library of Names
			Nest(30, -560, 3); Nest(80, -520, 3); Nest(60, -600, 3);                                     // Refectory
			Nest(-215, -255, 3); Nest(-185, -245, 3); Nest(-200, -270, 3);                               // Crypt L1
			Nest(700, -400, 2); Nest(-800, 500, 2); Nest(600, 0, 2);
			Corrupts = {
				{TEXT("ChoirPraying"), M2(-610, 22), 0.0f, true},
				{TEXT("CloisterWeeper"), M2(-800, 520), 90.0f, true},
				// kneeling at the foot of the altar, north of where the Fall plays and Soren speaks: a choice made right after
				// hearing what he did (it stood on the altar steps, hostile, in the middle of both - STORYPATH.md 1.2)
				{TEXT("AltarSteps"), M2(196, 18), 200.0f, true},
				{TEXT("LibraryScribe"), M2(-705, -550), 45.0f, true},
				{TEXT("RefectoryHost"), M2(50, -540), 270.0f, false},
				{TEXT("BellTowerKeeper"), M2(345, -520), 180.0f, false},
			};
			// The west doors open only once Soren has said what happened (Scene 14): the revelation is the turn of
			// the story, and the way to the dawn should not be found before it. Until then the doors send Auren back
			// to the altar, and the gate's pillar of light stays dark.
			Gates.Add({M2(-1160, 0), 180.0f, TEXT("/Game/Maps/Regions/Lvl_BreakingDawn"), M(26), TEXT("Cath.SorenRevelation"),
			           NSLOCTEXT("DawnBeyondDeath", "CathGateShutTitle", "The west doors are shut"),
			           NSLOCTEXT("DawnBeyondDeath", "CathGateShutHint", "Something waits at the altar, at the east end of the nave.")});

			// DIALOGUE.md 3.4 - fires as Auren reaches the West Gate, well short of the gate's own trigger (after the revelation)
			DialogueTriggers.Add({TEXT("Cath.Soren.06"), M2(-1090, 50), M(15), false, TEXT("Cath.SorenRevelation")});

			// SOREN.md 3.3 - the empty place: two plinths, one fallen toward the other, in the nave
			KeepsakeLanterns.Add({M2(-250, -8), false, 90.0f, EDBDKeepsake::PairedPlinths});
			// ...and the same two Angels in relief on the way in, one a half-step ahead of the other
			KeepsakeLanterns.Add({M2(1040, -30), false, 0.0f, EDBDKeepsake::WingRelief});

			// The processional way is the record of the fall, room by room (STORYPATH.md 3.3): the Sickness at the plaza's
			// west steps, the Vigil in the Chapter House, the Refusal at the Passing Door, the Fall before the altar, and then
			// Soren, already there. Each is on the road, in that order; nothing has to be found off it.
			// SOREN.md 3.3 - beat F (The Sickness), the first time the dark shows in him (it was in the Library of Names,
			// 550 m off the road and after the revelation along it)
			MemoryVignettes.Add({TEXT("Cath.MemSickness"), TEXT("Sickness"), M2(870, -6.5f), M(20), 0.0f, FVector2D(M(4), 0.0f)});
			// ...and his one regret, at the two plinths, once he has said what happened (it played before he had spoken at all)
			DialogueTriggers.Add({TEXT("Cath.Soren.07"), M2(-250, -8), M(12), false, TEXT("Cath.SorenRevelation")});

			// STORY.md Scene 13 - the Cathedral's three Echoes, silent (DIALOGUE.md 3.2: "no subtitles"). Ghost-walk readings
			// of each beat, not full choreography.
			// Echo 1: the Vigil - inside the Chapter House, which stands on the way (ChapterX): Auren keeps watch beside him
			MemoryEchoScenes.Add({TEXT("Cath.EchoVigil"), M2(ChapterX + 12.0f, 0), M(16), M2(ChapterX + 6.0f, 5), M2(ChapterX + 2.0f, 5), 120.0f, 2.0f, 4.0f});
			// Echo 2: the Refusal - at the Passing Door beside the way: they go to it together; he does not go through
			MemoryEchoScenes.Add({TEXT("Cath.EchoRefusal"), M2(PassingDoorX, -4), M(14), M2(PassingDoorX, -8), M2(PassingDoorX, PassingDoorY + 5.0f), 90.0f, 3.0f, 2.0f});
			// Echo 3: the Fall - before the altar's east face, where the road turns into the south aisle (its trigger stood on
			// the altar steps, 28 m from the road, and never fired)
			MemoryEchoScenes.Add({TEXT("Cath.EchoFall"), M2(212, -14), M(14), M2(208, 8), M2(196, 4), 60.0f, 3.0f, 2.5f});

			// STORY.md Scene 14 - Soren's Revelation, all four lines canon (DIALOGUE.md 3.3). Soren is
			// already standing at the Altar when Auren arrives. DIALOGUE.md has it "after Echo 3": on the road the Fall's
			// trigger comes 50 m before this one, so whoever walks the road sees it first.
			// He stands at the foot of its west steps, turned to the south aisle Auren comes by (185 m was under the altar slab).
			// The trigger spans the nave's width (80 m), so walking its length past the altar cannot miss it.
			SorenScenes.Add({TEXT("Cath.SorenRevelation"), M2(140, 8), M(38), M2(166, 0), 255.0f,
			                  17.0f, 23.0f, M(10), TEXT("Cath.Soren.01"),
			                  {TEXT("Cath.Soren.02"), TEXT("Cath.Soren.03"), TEXT("Cath.Soren.04")}, 4.5f});

			// STORY.md Scene 15 - Grace 4: the frozen forms illuminate and the Lurkers scatter, restoring
			// Light, when Auren is deep in the Library of Names (heaviest Lurker density in the region).
			// Cath.Soren.05 (DIALOGUE.md 3.4) fires alongside it.
			GraceEvents.Add({TEXT("Cath.Grace4"), M2(-480, -8), EGraceTriggerCondition::PlayerProximity, M(14), 0.3f, TEXT("Cath.Soren.05"),
			                 EDBDAbility::Sanctum});      // FINALE.md §2: the frozen forms give Sanctum

			// The processional line: the east stair, the plaza, up the nave to the altar (the revelation opens the west
			// doors), round it, on through the choir to the west gate.
			// (Through the plaza between its rows of pedestals; round the altar by the south aisle, between the column rows;
			// back to the nave's centre through the gap between two columns; the centre line clears the choir stalls.)
			for (float X = 1110.0f; X > 780.0f; X -= 40.0f) Route.Add(M2(X, -6.5f));
			for (float X = 760.0f; X > 240.0f; X -= 40.0f) Route.Add(M2(X, 0));
			Route.Add(M2(205, -22));
			Route.Add(M2(160, -22));
			Route.Add(M2(160, 0));
			for (float X = 120.0f; X > -1160.0f; X -= 40.0f) Route.Add(M2(X, 0));
			Route.Add(M2(-1160, 0));

			// AMBUSHES.md - the dark rises in the precinct: two before the altar, two after Soren's words (the last after Sanctum).
			auto Ambush = [this](const TCHAR* AmbushId, const FText& AmbushName, float X, TArray<FDBDAmbushWave> Waves)
			{
				Ambushes.Add({FName(AmbushId), AmbushName, M2(X, 0.0f), MoveTemp(Waves)});
			};
			Ambush(TEXT("Cath1"), NSLOCTEXT("DBDAmbush", "Cath1", "The Plaza of the Kneeling"), 950.0f, {{4}, {4, 1}});
			Ambush(TEXT("Cath2"), NSLOCTEXT("DBDAmbush", "Cath2", "The Nave"), 700.0f, {{4, 1}, {4, 0, 1}});
			Ambush(TEXT("Cath3"), NSLOCTEXT("DBDAmbush", "Cath3", "The Choir"), -300.0f, {{4, 1}, {4}});
			Ambush(TEXT("Cath4"), NSLOCTEXT("DBDAmbush", "Cath4", "The West Doors"), -860.0f, {{4, 1}, {4}, {3, 1, 2}});

			Objectives = {
				{NSLOCTEXT("DBDObjective", "CathWay", "Go up the processional way"),
				 NSLOCTEXT("DBDObjective", "CathWayDetail", "West from the plaza, to the Chapter House."),
				 M2(ChapterX, 0), TEXT("Cath.EchoVigil"), M(40)},
				{NSLOCTEXT("DBDObjective", "CathDoor", "Find the Passing Door"),
				 NSLOCTEXT("DBDObjective", "CathDoorDetail", "A door that opens onto nothing, beside the way."),
				 M2(PassingDoorX, PassingDoorY + 4.0f), TEXT("Cath.EchoRefusal"), M(40)},
				{NSLOCTEXT("DBDObjective", "CathAltar", "Go up to the altar"),
				 NSLOCTEXT("DBDObjective", "CathAltarDetail", "At the east end of the nave, under the great oculus."),
				 M2(160, 0), TEXT("Cath.SorenRevelation")},
				{NSLOCTEXT("DBDObjective", "CathWest", "Go out by the west doors"),
				 NSLOCTEXT("DBDObjective", "CathWestDetail", "On through the choir, toward the dawn."),
				 M2(-1160, 0), NAME_None},
			};
		}

		/** The Chapter House stands on the processional way, and the road runs through it east to west (m). */
		static constexpr float ChapterX = 560.0f;
		/** The Passing Door, beside the way on its south side, facing it (m). */
		static constexpr float PassingDoorX = 400.0f, PassingDoorY = -22.0f;

		float HeightM(float X, float Y) const
		{
			float H = 0.35f * DBDNoise::Fbm2D(X / 55.0f, Y / 55.0f, Seed, 2);
			// crypt levels sink below the precinct floor
			{
				const float Q = FMath::Max(FMath::Abs(X + 200.0f) / 35.0f, FMath::Abs(Y + 250.0f) / 35.0f);
				H -= 30.0f * (1.0f - SmoothStep(0.86f, 1.02f, Q));
			}
			{
				const float Q = FMath::Max(FMath::Abs(X) / 25.0f, FMath::Abs(Y + 250.0f) / 25.0f);
				H -= 32.0f * (1.0f - SmoothStep(0.86f, 1.02f, Q));
			}
			// a ramp down into the Ossuary, and a long descending corridor from it to the lower vault
			// (the ramp fell 30 m in 27 m, 48 degrees, and could not be walked: now 110 m, 15 degrees)
			{
				const float T = FMath::Clamp((X + 345.0f) / 110.0f, 0.0f, 1.0f);
				const float Lane = 1.0f - SmoothStep(3.0f, 6.0f, FMath::Abs(Y + 250.0f));
				if (X > -345.0f && X < -234.0f) H = FMath::Min(H, FMath::Lerp(0.0f, -30.0f, T) + (1.0f - Lane) * 60.0f);
				const float T2 = FMath::Clamp((X + 165.0f) / 140.0f, 0.0f, 1.0f);
				if (X > -166.0f && X < -24.0f) H = FMath::Min(H, FMath::Lerp(-30.0f, -62.0f, T2) + (1.0f - Lane) * 90.0f);
			}
			// the great stair climbs 5.4 m (12 steps of 45 cm) from the plaza floor at x 1090 to the forecourt at the gate: the
			// forecourt stands at the top of it
			H += 5.2f * SmoothStep(1096.0f, 1100.6f, X) * (1.0f - SmoothStep(1140.0f, 1160.0f, X));
			// the precinct wall's foot: ground climbs steeply outside it
			H += 70.0f * SmoothStep(1170.0f, 1240.0f, FMath::Max(FMath::Abs(X), FMath::Abs(Y)) + (FMath::Abs(Y) < 26.0f && FMath::Abs(X) > 1100.0f ? -80.0f : 0.0f));
			return H;
		}

		virtual float Height(float X, float Y) const override { return HeightM(X / 100.0f, Y / 100.0f) * 100.0f; }

		virtual FColor TerrainColour(float X, float Y, float Z, const FVector& Normal) const override
		{
			const float Xm = X / 100.0f, Ym = Y / 100.0f;
			float Garden = 0.0f;
			for (int32 sx = -1; sx <= 1; sx += 2)
			{
				for (int32 sy = -1; sy <= 1; sy += 2)
				{
					Garden = FMath::Max(Garden, 1.0f - SmoothStep(0.7f, 0.95f, FMath::Max(FMath::Abs(Xm - sx * 800.0f) / 60.0f, FMath::Abs(Ym - sy * 500.0f) / 45.0f)));
				}
			}
			const float Rock = FMath::Clamp((1.0f - Normal.Z) * 3.0f + 0.4f * Garden, 0.0f, 1.0f);
			const float Paved = FMath::Clamp(1.0f - 0.9f * Garden - 0.5f * SmoothStep(1150.0f, 1200.0f, FMath::Max(FMath::Abs(Xm), FMath::Abs(Ym))), 0.0f, 1.0f);
			return FColor(static_cast<uint8>(Rock * 255), static_cast<uint8>(Paved * 255), 0, 255);
		}

		virtual FDBDAtmosphere Atmosphere() const override
		{
			FDBDAtmosphere A;
			A.SkyZenith = FLinearColor(0.0012f, 0.0016f, 0.004f);
			A.SkyHorizon = FLinearColor(0.008f, 0.010f, 0.020f);
			A.SkyGround = FLinearColor(0.002f, 0.002f, 0.005f);
			A.GlowColor = FLinearColor(0.85f, 0.85f, 1.0f);
			A.GlowDirection = FVector(-0.4f, 0.0f, 0.9f);
			A.GlowPower = 40.0f;
			A.GlowStrength = 1.2f;
			A.FogColor = FLinearColor(0.035f, 0.042f, 0.065f);
			A.FogDensity = 0.0032f;
			A.FogHeightFalloff = 0.004f;
			A.FogStartDistance = 300.0f;
			A.SunColor = FLinearColor(0.7f, 0.8f, 1.0f);
			A.SunIntensity = 4.5f;
			A.SunRotation = FRotator(-72.0f, 200.0f, 0.0f);
			A.SkyLightColor = FLinearColor(0.16f, 0.19f, 0.3f);
			A.SkyLightIntensity = 2.0f;
			A.FillColor = FLinearColor(0.5f, 0.6f, 1.0f);
			A.FillIntensity = 1.4f;
			A.FillRotation = FRotator(-18.0f, 20.0f, 0.0f);
			A.ParticleColor = FLinearColor(0.8f, 0.85f, 1.0f);
			A.ParticleCount = 600;
			A.ParticleFall = 8.0f;             // dust hangs almost still
			A.ParticleSize = 2.6f;
			return A;
		}

		virtual void MaterialPaths(TArray<FString>& Out) const override
		{
			Out = {TEXT("/Game/World/Materials/MI_Cath_Terrain"), TEXT("/Game/World/Materials/MI_Cath_Stone"), TEXT("/Game/World/Materials/MI_Cath_DarkStone"),
			       TEXT("/Game/World/Materials/MI_Cath_Wood"), TEXT("/Game/World/Materials/MI_Cath_Ember"), TEXT("/Game/World/Materials/MI_Cath_Statue"),
			       TEXT("/Game/World/Materials/MI_Cath_Water"), TEXT("/Game/World/Materials/MI_Cath_Beam")};
		}

		virtual void BuildChunk(const FIntPoint& Coord, const FBox2D& Bounds, FDBDMeshBuilder& B) const override;
		virtual void BuildBeacon(FDBDMeshBuilder& B) const override;

	private:
		void Nave(FDBDMeshBuilder& B) const;
		void PlazaAndGates(FDBDMeshBuilder& B) const;
		void Cloisters(FDBDMeshBuilder& B) const;
		void Halls(FDBDMeshBuilder& B) const;
		void BellTower(FDBDMeshBuilder& B) const;
		void Library(FDBDMeshBuilder& B) const;
		void Crypts(FDBDMeshBuilder& B) const;
		void ChoirLoft(FDBDMeshBuilder& B) const;
		void Precinct(FDBDMeshBuilder& B, const FBox2D& Bounds) const;
		void ShatteredPrecinct(FDBDMeshBuilder& B, const FBox2D& Bounds) const;
		bool IsOpenGround(float Xm, float Ym) const;
		void ShrineDressing(FDBDMeshBuilder& B) const;
	};

	bool NearCath(const FBox2D& Bounds, float Xm, float Ym, float Rm)
	{
		const float X = Xm * 100.0f, Y = Ym * 100.0f, R = Rm * 100.0f;
		return X + R >= Bounds.Min.X && X - R <= Bounds.Max.X && Y + R >= Bounds.Min.Y && Y - R <= Bounds.Max.Y;
	}
	FColor Cold(FDBDRng& R, uint8 Glow = 0) { return DBDColor(static_cast<uint8>(R.Range(60, 210)), Glow, static_cast<uint8>(R.Range(0, 70))); }
}

void FCathedral::BuildChunk(const FIntPoint& Coord, const FBox2D& Bounds, FDBDMeshBuilder& B) const
{
	if (NearCath(Bounds, 0, 0, 210)) Nave(B);
	if (NearCath(Bounds, 950, 0, 230)) PlazaAndGates(B);
	if (NearCath(Bounds, -1150, 0, 40)) PlazaAndGates(B);
	Cloisters(B);
	Halls(B);
	if (NearCath(Bounds, 350, -550, 70)) BellTower(B);
	if (NearCath(Bounds, -700, -550, 90)) Library(B);
	if (NearCath(Bounds, -100, -250, 110)) Crypts(B);
	if (NearCath(Bounds, -600, 0, 90)) ChoirLoft(B);
	Precinct(B, Bounds);
	ShatteredPrecinct(B, Bounds);
	ShrineDressing(B);

	// rubble and fallen columns strewn across the floors
	FDBDRng R(Coord.X, Coord.Y, Seed);
	const FVector2D Size = Bounds.GetSize();
	const FVector2D C = Bounds.GetCenter();
	if (FMath::Abs(C.X / 100.0f) < 1180.0f && FMath::Abs(C.Y / 100.0f) < 1180.0f)
	{
		for (int32 i = 0; i < 16; ++i)
		{
			const FVector2D P(Bounds.Min.X + R.Float() * Size.X, Bounds.Min.Y + R.Float() * Size.Y);
			if (Height(P.X, P.Y) < -500.0f) continue;
			const FVector G = GroundAt(P.X, P.Y);
			if (R.Chance(0.55f)) B.Rock(G - FVector(0, 0, 10), R.Range(30.0f, 120.0f), Cold(R), Coord.X * 31 + i, DBDSection::DarkStone);
			else B.BoxYaw(DBDSection::DarkStone, G + FVector(0, 0, 25), FVector(R.Range(60, 200), R.Range(40, 120), R.Range(20, 50)), R.Range(0, 360), Cold(R), 0.12f, Coord.Y * 17 + i);
		}
	}
}

// ─────────────────────────────────────────────────────────────────────────────
void FCathedral::Nave(FDBDMeshBuilder& B) const
{
	// four rows of 60 m columns, a barrel vault broken open to the sky, clerestory walls with empty windows,
	// frozen forms in every bay, and pale shafts of light
	for (int32 row = 0; row < 4; ++row)
	{
		const float Ym = (row < 2 ? -1 : 1) * (row % 2 == 0 ? 30.0f : 14.0f);
		for (int32 i = 0; i < 20; ++i)
		{
			FDBDRng R(row, i, Seed + 3);
			const float Xm = -190.0f + i * 20.0f;
			const FVector G = FVector(M(Xm), M(Ym), M(HeightM(Xm, Ym)));
			if (!B.Visible(G, 7000)) continue;
			B.Column(G, M(60.0f) * R.Range(0.92f, 1.0f), 420.0f, Cold(R), 100 + row * 20 + i, R.Chance(0.12f) ? R.Range(0.3f, 0.7f) : 0.0f, true, true, 0.0f, 16);
		}
	}
	// barrel vault ribs over the central nave, open in places
	for (int32 i = 0; i < 10; ++i)
	{
		FDBDRng R(i, 77, Seed);
		const FVector Base = FVector(M(-180.0f + i * 40.0f), 0, M(60.0f));
		if (!B.Visible(Base, 5000)) continue;
		if (R.Chance(0.35f)) continue;                   // a collapsed bay: light comes in
		B.Arch(Base, 90.0f, M(28.0f), M(22.0f), 0.0f, 200.0f, 1400.0f, 380.0f, Cold(R), 300 + i, R.Range(0.0f, 0.35f), 40.0f, true, 17);
	}
	// side aisle arches
	for (int32 side = -1; side <= 1; side += 2)
	{
		for (int32 i = 0; i < 20; ++i)
		{
			FDBDRng R(side, i, Seed + 9);
			const FVector Base = FVector(M(-190.0f + i * 20.0f), M(side * 22.0f), M(40.0f));
			if (!B.Visible(Base, 3000)) continue;
			if (R.Chance(0.25f)) continue;
			B.Arch(Base, 0.0f, M(12.0f), M(9.0f), 0.0f, 160.0f, 1200.0f, 260.0f, Cold(R), 400 + i, R.Range(0.0f, 0.4f), 30.0f, true, 13);
		}
	}
	// clerestory / outer walls with window gaps and the frozen forms inside them
	for (int32 side = -1; side <= 1; side += 2)
	{
		for (int32 i = 0; i < 20; ++i)
		{
			FDBDRng R(side, i, Seed + 13);
			const float X0 = -200.0f + i * 20.0f;
			const float Ym = side * 40.0f;
			const FVector G = FVector(M(X0 + 10.0f), M(Ym), M(HeightM(X0, Ym)));
			if (!B.Visible(G, 4500)) continue;
			// pier and lintel leave a tall empty window
			B.Box(DBDSection::Stone, G + FVector(-M(7.0f), 0, M(35.0f)), FVector(M(3.0f), 500.0f, M(35.0f)), FQuat::Identity, Cold(R), 0.01f, 500 + i * 2);
			B.Box(DBDSection::Stone, G + FVector(M(7.0f), 0, M(35.0f)), FVector(M(3.0f), 500.0f, M(35.0f)), FQuat::Identity, Cold(R), 0.01f, 501 + i * 2);
			B.Box(DBDSection::Stone, G + FVector(0, 0, M(8.0f)), FVector(M(4.0f), 500.0f, M(8.0f)), FQuat::Identity, Cold(R), 0.01f, 502 + i);
			// tracery: two thin mullions
			for (int32 k = -1; k <= 1; k += 2)
			{
				B.Box(DBDSection::Stone, G + FVector(k * M(2.0f), 0, M(48.0f)), FVector(30.0f, 60.0f, M(20.0f)), FQuat::Identity, Cold(R), 0.0f, 503 + k);
			}
			// frozen forms half-emerging from the wall, some mid-fall, some mid-reach
			const float Ang = (side < 0 ? 0.0f : 180.0f);
			B.Statue(G + FVector(R.Range(-M(6.0f), M(6.0f)), -side * 380.0f, R.Range(0.0f, M(16.0f))), Ang + R.Range(-20, 20), M(16.0f), DBDColor(200, 90, 20), 600 + i * 2 + side, false, R.Int(0, 2));
		}
	}
	// the Altar of Passing at the east end, under the largest oculus
	{
		const FVector G(M(186.0f), 0, M(HeightM(186.0f, 0.0f)));
		for (int32 s = 0; s < 6; ++s)
		{
			B.Box(DBDSection::Stone, G + FVector(-M(6.0f) - s * 90.0f, 0, s * 45.0f + 22.0f), FVector(M(6.0f) - s * 40.0f, M(12.0f) - s * 60.0f, s * 22.5f + 22.0f), FQuat::Identity, DBDColor(190, 0, 0), 0.0f, 700 + s);
		}
		B.Box(DBDSection::Stone, G + FVector(M(2.0f), 0, 330), FVector(M(3.0f), M(1.8f), 110), FQuat::Identity, DBDColor(220, 0, 0), 0.01f, 710);
		B.Cylinder(DBDSection::Beam, G + FVector(M(1.0f), 0, 0), M(6.0f), M(11.0f), M(115.0f), 16, DBDColor(255, 0, 0), false);
	}
}

void FCathedral::PlazaAndGates(FDBDMeshBuilder& B) const
{
	FDBDRng R(9, 9, Seed);
	// the Plaza of the Kneeling: rows of empty pedestals
	for (int32 row = -7; row <= 7; ++row)
	{
		for (int32 col = 0; col < 22; ++col)
		{
			FDBDRng Rp(row, col, Seed + 21);
			if (Rp.Chance(0.07f)) continue;
			const float Xm = 800.0f + col * 12.0f;
			const float Ym = row * 13.0f;
			const FVector G = FVector(M(Xm), M(Ym), M(HeightM(Xm, Ym)));
			if (!B.Visible(G, 600)) continue;
			B.Box(DBDSection::Stone, G + FVector(0, 0, 55), FVector(110, 110, 55), FQuat::Identity, Cold(Rp), 0.03f, row * 31 + col);
			if (Rp.Chance(0.03f)) B.Statue(G + FVector(0, 0, 110), 180.0f, 380.0f, DBDColor(180, 0, 60), row * 7 + col, false, 2, DBDSection::Special);
		}
	}
	// the great stair and the eastern gate: 30 m doors, ajar
	const float Zg = HeightM(1120.0f, 0.0f);
	// (the flight climbs from the plaza floor to the forecourt, which HeightM raises to meet its top: with the forecourt only 4 m up
	// its east end was a 5 m blank wall across the road, 29 m from where Auren starts)
	B.Stairs(FVector(M(1090.0f), 0, M(HeightM(1090.0f, 0.0f)) - 20.0f), 0.0f, 12, M(28.0f), 45.0f, 90.0f, DBDColor(180, 0, 60));
	for (int32 side = -1; side <= 1; side += 2)
	{
		B.Column(FVector(M(1150.0f), M(side * 18.0f), M(Zg)), M(38.0f), 620.0f, DBDColor(190, 0, 60), 900 + side, 0.0f, true);
		B.BoxYaw(DBDSection::Wood, FVector(M(1150.0f), M(side * 8.0f), M(Zg + 15.0f)), FVector(120.0f, M(7.5f), M(15.0f)), side * 25.0f, DBDColor(120, 0, 100), 0.01f, 910 + side);
	}
	B.Arch(FVector(M(1150.0f), 0, M(Zg)), 90.0f, M(26.0f), M(12.0f), M(30.0f), 800.0f, 1400.0f, 700.0f, DBDColor(180, 0, 50), 920, 0.0f, 0.0f, true, 19);
	// the western gate mirrors it, closer to ruin
	const float Zw = HeightM(-1150.0f, 0.0f);
	for (int32 side = -1; side <= 1; side += 2)
	{
		B.Column(FVector(M(-1150.0f), M(side * 16.0f), M(Zw)), M(34.0f), 560.0f, DBDColor(170, 0, 80), 930 + side, R.Range(0.0f, 0.3f), true);
	}
	B.Arch(FVector(M(-1150.0f), 0, M(Zw)), 90.0f, M(22.0f), M(10.0f), M(28.0f), 700.0f, 1200.0f, 600.0f, DBDColor(170, 0, 80), 940, 0.15f, 60.0f, true, 17);
}

void FCathedral::Cloisters(FDBDMeshBuilder& B) const
{
	for (int32 sx = -1; sx <= 1; sx += 2)
	{
		for (int32 sy = -1; sy <= 1; sy += 2)
		{
			const float Cx = sx * 800.0f, Cy = sy * 500.0f;
			if (!B.Visible(FVector(M(Cx), M(Cy), 0), M(90.0f))) continue;
			// a colonnade around a dead garden
			for (int32 i = 0; i < 18; ++i)
			{
				for (int32 side = 0; side < 4; ++side)
				{
					FDBDRng R(sx * 7 + sy * 3 + i, side, Seed + 41);
					const float Hx = 80.0f, Hy = 58.0f;
					float Xm = Cx, Ym = Cy;
					if (side == 0) { Xm += -Hx + i * (2 * Hx / 17.0f); Ym += -Hy; }
					if (side == 1) { Xm += -Hx + i * (2 * Hx / 17.0f); Ym += Hy; }
					if (side == 2 && i < 12) { Xm += -Hx; Ym += -Hy + i * (2 * Hy / 11.0f); }
					else if (side == 2) continue;
					if (side == 3 && i < 12) { Xm += Hx; Ym += -Hy + i * (2 * Hy / 11.0f); }
					else if (side == 3) continue;
					if (R.Chance(0.1f)) continue;
					B.Column(FVector(M(Xm), M(Ym), M(HeightM(Xm, Ym))), M(R.Range(9.0f, 12.0f)), 90.0f, Cold(R), 1000 + i * 4 + side, R.Chance(0.2f) ? R.Range(0.3f, 0.9f) : 0.0f, true, true, 0.0f, 12);
				}
			}
			// the one white flower that survives, if Repentance is high (always present as geometry; the region actor can hide it later)
			if (sx == 1 && sy == 1)
			{
				B.Ellipsoid(DBDSection::Glow, FVector(M(Cx), M(Cy), M(HeightM(Cx, Cy)) + 40.0f), FVector(28, 28, 22), FQuat::Identity, 8, 5, DBDColor(255, 255, 0), 0.0f, 3);
				B.Strut(DBDSection::Wood, FVector(M(Cx), M(Cy), M(HeightM(Cx, Cy))), FVector(M(Cx), M(Cy), M(HeightM(Cx, Cy)) + 35.0f), 4.0f, 3.0f, 5, DBDColor(200, 0, 100), 4);
			}
		}
	}
}

void FCathedral::Halls(FDBDMeshBuilder& B) const
{
	FDBDRng R(5, 5, Seed);
	// Weighing Hall: giant scales with empty pans
	if (B.Visible(FVector(M(200.0f), M(550.0f), 0), M(70.0f)))
	{
		const FVector G(M(200.0f), M(550.0f), M(HeightM(200.0f, 550.0f)));
		B.Wall(G + FVector(-M(50.0f), -M(30.0f), 0), G + FVector(M(50.0f), -M(30.0f), 0), M(24.0f), 500.0f, DBDColor(120, 0, 60), 1, 0.3f);
		B.Wall(G + FVector(-M(50.0f), M(30.0f), 0), G + FVector(M(50.0f), M(30.0f), 0), M(24.0f), 500.0f, DBDColor(120, 0, 60), 2, 0.3f);
		B.Column(G + FVector(-M(12.0f), 0, 0), M(20.0f), 300.0f, DBDColor(150, 0, 60), 3, 0.0f, true);
		B.Column(G + FVector(M(12.0f), 0, 0), M(20.0f), 300.0f, DBDColor(150, 0, 60), 4, 0.0f, true);
		B.Strut(DBDSection::DarkStone, G + FVector(-M(12.0f), 0, M(20.0f)), G + FVector(M(12.0f), 0, M(20.0f)), 160, 160, 8, DBDColor(120, 0, 60), 5);
		for (int32 s = -1; s <= 1; s += 2)
		{
			B.Cylinder(DBDSection::Stone, G + FVector(s * M(12.0f), 0, M(9.0f)), M(6.0f), M(6.5f), 50, 16, DBDColor(170, 0, 60), true);
			B.Strut(DBDSection::DarkStone, G + FVector(s * M(12.0f), 0, M(20.0f)), G + FVector(s * M(12.0f), M(3.0f), M(9.0f) + 50), 12, 12, 4, DBDColor(100, 0, 80), 6 + s);
		}
	}
	// Chapter House: octagonal, vaulted - on the processional way, with a door east and west, so the road runs through it
	// and the Vigil plays inside (it stood 550 m north of the road, STORYPATH.md 1.2). Turned an eighth so a face, not a
	// corner, meets the road at each door.
	if (B.Visible(FVector(M(ChapterX), 0, 0), M(40.0f)))
	{
		const FVector G(M(ChapterX), 0, M(HeightM(ChapterX, 0.0f)));
		for (int32 i = 0; i < 8; ++i)
		{
			const float A0 = PI / 8.0f + 2 * PI * i / 8.0f, A1 = PI / 8.0f + 2 * PI * (i + 1) / 8.0f;
			B.Column(G + FVector(FMath::Cos(A0), FMath::Sin(A0), 0) * M(30.0f), M(30.0f), 220.0f, DBDColor(170, 0, 60), 30 + i, 0.0f, true);
			if (i == 7 || i == 3) continue;   // the doors: east (the face at 0 degrees) and west (180)
			B.Wall(G + FVector(FMath::Cos(A0), FMath::Sin(A0), 0) * M(30.0f), G + FVector(FMath::Cos(A1), FMath::Sin(A1), 0) * M(30.0f), M(28.0f), 600.0f, DBDColor(150, 0, 70), 20 + i, 0.2f);
		}
		B.Ellipsoid(DBDSection::Stone, G + FVector(0, 0, M(30.0f)), FVector(M(30.0f), M(30.0f), M(12.0f)), FQuat::Identity, 14, 6, DBDColor(150, 0, 50), 0.05f, 40);
	}
	// the Passing Door: a door that opens onto nothing, standing alone beside the way, facing it, filled with light
	// (it was 62 m down in the crypts, 266 m off the road, and no one who followed the road saw it)
	if (B.Visible(FVector(M(PassingDoorX), M(PassingDoorY), 0), M(30.0f)))
	{
		const FVector G(M(PassingDoorX), M(PassingDoorY), M(HeightM(PassingDoorX, PassingDoorY)));
		B.Box(DBDSection::Stone, G + FVector(0, 0, 30.0f), FVector(M(9.0f), M(4.0f), 30.0f), FQuat::Identity, DBDColor(170, 0, 60), 0.0f, 52);   // its threshold
		B.Arch(G + FVector(0, 0, 60.0f), 0.0f, M(8.0f), M(6.0f), M(9.0f), 320.0f, 600.0f, 320.0f, DBDColor(170, 0, 60), 50, 0.0f, 0.0f, true, 15);
		B.Box(DBDSection::Beam, G + FVector(0, 0, 60.0f + M(7.5f)), FVector(M(4.0f), 30.0f, M(7.5f)), FQuat::Identity, DBDColor(255, 0, 0), 0.0f, 51);
	}
	// Refectory: long tables with hollow armour seated
	if (B.Visible(FVector(M(50.0f), M(-550.0f), 0), M(60.0f)))
	{
		for (int32 t = -2; t <= 2; ++t)
		{
			const FVector G(M(50.0f), M(-550.0f + t * 12.0f), M(HeightM(50.0f, -550.0f)));
			B.Box(DBDSection::Wood, G + FVector(0, 0, 100), FVector(M(40.0f), 90.0f, 12.0f), FQuat::Identity, DBDColor(140, 0, 60), 0.01f, 60 + t);
			for (int32 k = 0; k < 10; ++k)
			{
				FDBDRng Rs(t, k, Seed + 19);
				if (Rs.Chance(0.25f)) continue;
				for (int32 side = -1; side <= 1; side += 2)
				{
					const FVector P = G + FVector(-M(36.0f) + k * M(8.0f), side * 170.0f, 0);
					B.Cylinder(DBDSection::Special, P + FVector(0, 0, 60), 40, 34, 90, 8, DBDColor(200, 0, 0), false, 0.05f, k);
					B.Ellipsoid(DBDSection::Special, P + FVector(0, 0, 190), FVector(26, 28, 32), FQuat::Identity, 8, 5, DBDColor(210, 0, 0), 0.04f, k + 9);
				}
			}
		}
		B.Wall(FVector(M(5.0f), M(-585.0f), 0), FVector(M(95.0f), M(-585.0f), 0), M(18.0f), 400.0f, DBDColor(130, 0, 70), 70, 0.3f);
	}
}

void FCathedral::BellTower(FDBDMeshBuilder& B) const
{
	FDBDRng R(350, 550, Seed);
	const FVector G(M(350.0f), M(-550.0f), M(HeightM(350.0f, -550.0f)));
	float Z = 0.0f;
	for (int32 i = 0; i < 9; ++i)
	{
		const float W = M(20.0f) - i * 55.0f;
		B.BoxYaw(DBDSection::Stone, G + FVector(0, 0, Z + M(10.0f)), FVector(W, W, M(10.0f)), 0.0f, Cold(R), 0.01f, 80 + i);
		// arched openings on every face
		for (int32 f = 0; f < 4; ++f)
		{
			const float A = f * 90.0f;
			B.BoxYaw(DBDSection::DarkStone, G + FVector(FMath::Cos(FMath::DegreesToRadians(A)) * W, FMath::Sin(FMath::DegreesToRadians(A)) * W, Z + M(11.0f)),
			         FVector(60.0f, M(3.0f), M(4.0f)), A, DBDColor(30, 0, 120), 0.0f, 90 + i * 4 + f);
		}
		Z += M(20.0f);
	}
	// spire, bell chamber, the silent bell (clapper removed)
	B.Cylinder(DBDSection::Stone, G + FVector(0, 0, Z), M(9.0f), 40.0f, M(36.0f), 8, DBDColor(170, 0, 50), false);
	B.Ellipsoid(DBDSection::DarkStone, G + FVector(0, 0, M(150.0f)), FVector(M(4.0f), M(4.0f), M(5.0f)), FQuat::Identity, 12, 8, DBDColor(120, 90, 90), 0.02f, 120, false);
	// the stair: 400 steps spiralling round the outside
	for (int32 s = 0; s < 200; ++s)
	{
		const float A = s * 0.21f;
		const float Rad = M(22.0f) - s * 3.0f;
		B.BoxYaw(DBDSection::Stone, G + FVector(FMath::Cos(A) * Rad, FMath::Sin(A) * Rad, 90.0f + s * 76.0f), FVector(260.0f, 150.0f, 22.0f), FMath::RadiansToDegrees(A) + 90.0f, Cold(R), 0.02f, 200 + s);
	}
}

void FCathedral::Library(FDBDMeshBuilder& B) const
{
	// the Library of Names: a labyrinth of stone stacks
	const float Cx = -700.0f, Cy = -550.0f;
	for (int32 gx = -6; gx <= 6; ++gx)
	{
		for (int32 gy = -5; gy <= 5; ++gy)
		{
			FDBDRng R(gx, gy, Seed + 51);
			const float Xm = Cx + gx * 10.0f, Ym = Cy + gy * 10.0f;
			const FVector G(M(Xm), M(Ym), M(HeightM(Xm, Ym)));
			if (!B.Visible(G, 1200)) continue;
			if (R.Chance(0.42f)) continue;
			const bool bAlongX = R.Chance(0.5f);
			B.BoxYaw(DBDSection::Stone, G + FVector(0, 0, M(4.0f)), bAlongX ? FVector(M(4.5f), 90.0f, M(4.0f)) : FVector(90.0f, M(4.5f), M(4.0f)), 0.0f, Cold(R), 0.02f, gx * 41 + gy);
			// tablets with names scratched out
			for (int32 k = 0; k < 4; ++k)
			{
				B.Box(DBDSection::DarkStone, G + FVector(bAlongX ? R.Range(-380, 380) : (R.Chance(0.5f) ? 100 : -100), bAlongX ? (R.Chance(0.5f) ? 100 : -100) : R.Range(-380, 380), M(1.0f + k * 1.6f)),
				        FVector(bAlongX ? 45.0f : 8.0f, bAlongX ? 8.0f : 45.0f, 40.0f), FQuat::Identity, DBDColor(100, 0, 100), 0.05f, gx * 5 + gy * 7 + k);
			}
		}
	}
}

void FCathedral::Crypts(FDBDMeshBuilder& B) const
{
	// stairs down into the two crypt levels, vault roofs, ossuary alcoves
	FDBDRng R(2, 2, Seed);
	const float Z1 = HeightM(-200.0f, -250.0f);
	const float Z2 = HeightM(0.0f, -250.0f);
	for (int32 i = 0; i < 12; ++i)
	{
		const float Ym = -284.0f + i * 5.6f;
		B.Box(DBDSection::Stone, FVector(M(-234.0f), M(Ym), M(Z1) + 200.0f), FVector(120.0f, 200.0f, 400.0f), FQuat::Identity, Cold(R), 0.02f, 10 + i);           // alcove piers
		B.Box(DBDSection::Stone, FVector(M(-166.0f), M(Ym), M(Z1) + 200.0f), FVector(120.0f, 200.0f, 400.0f), FQuat::Identity, Cold(R), 0.02f, 30 + i);
	}
	B.Vault(FVector(M(-200.0f), M(-250.0f), M(Z1) + M(8.0f)), 0.0f, M(66.0f), M(60.0f), M(8.0f), 120.0f, DBDColor(140, 0, 90), 3, 8);
	for (int32 i = 0; i < 6; ++i)
	{
		B.Ellipsoid(DBDSection::Glow, FVector(M(-220.0f + i * 8.0f), M(-256.0f + (i % 2) * 12.0f), M(Z1) + 90.0f), FVector(26, 26, 40), FQuat::Identity, 8, 5, DBDColor(255, 255, 0), 0.1f, i);
	}
	// level 2: the lower vault (the Passing Door stands above ground now, beside the processional way)
	B.Vault(FVector(0, M(-250.0f), M(Z2) + M(10.0f)), 90.0f, M(48.0f), M(30.0f), M(9.0f), 120.0f, DBDColor(130, 0, 100), 4, 6);
}

void FCathedral::ChoirLoft(FDBDMeshBuilder& B) const
{
	// stalls, and the triforium walkway above the west half of the nave
	FDBDRng R(6, 6, Seed);
	const float Z = HeightM(-600.0f, 0.0f);
	for (int32 side = -1; side <= 1; side += 2)
	{
		for (int32 i = 0; i < 14; ++i)
		{
			const FVector G(M(-680.0f + i * 5.0f), M(side * 10.0f), M(Z));
			B.Box(DBDSection::Wood, G + FVector(0, 0, 70), FVector(140.0f, 100.0f, 70.0f), FQuat::Identity, DBDColor(140, 0, 80), 0.02f, i + side * 20);
			B.Box(DBDSection::Wood, G + FVector(-70, 0, 160), FVector(20.0f, 100.0f, 100.0f), FQuat::Identity, DBDColor(140, 0, 80), 0.02f, i + 60);
		}
	}
	B.Box(DBDSection::Stone, FVector(M(-600.0f), M(-24.0f), M(Z + 30.0f)), FVector(M(70.0f), 260.0f, 40.0f), FQuat::Identity, DBDColor(150, 0, 60), 0.0f, 70);
	B.Box(DBDSection::Stone, FVector(M(-600.0f), M(24.0f), M(Z + 30.0f)), FVector(M(70.0f), 260.0f, 40.0f), FQuat::Identity, DBDColor(150, 0, 60), 0.0f, 71);
	B.Stairs(FVector(M(-536.0f), M(-24.0f), M(Z)), 180.0f, 30, 260.0f, 100.0f, 80.0f, DBDColor(150, 0, 60));
	for (int32 i = 0; i < 12; ++i)
	{
		B.Column(FVector(M(-660.0f + i * 10.0f), M(-24.0f), M(Z)), M(28.0f), 200.0f, DBDColor(170, 0, 60), 100 + i, 0.0f, true);
	}
}

void FCathedral::Precinct(FDBDMeshBuilder& B, const FBox2D& Bounds) const
{
	// the outer wall of the precinct, ragged and huge, leaving both gates open
	const float L = 1178.0f;
	auto Seg = [&](float X0, float Y0, float X1, float Y1, uint32 S)
	{
		B.Wall(FVector(M(X0), M(Y0), M(HeightM(X0, Y0))), FVector(M(X1), M(Y1), M(HeightM(X1, Y1))), M(38.0f), 1400.0f, DBDColor(90, 0, 50), S, 0.4f);
	};
	for (int32 i = -6; i < 6; ++i)
	{
		const float A = i * 200.0f, Bp = A + 200.0f;
		Seg(A, -L, Bp, -L, 1 + i);      // south
		Seg(A, L, Bp, L, 40 + i);       // north
		if (!(A > -30.0f && A < 30.0f)) { Seg(L, A, L, Bp, 80 + i); Seg(-L, A, -L, Bp, 120 + i); }   // east / west with gate gaps
	}
}

// ── the shattered precinct (WASTELAND.md) ───────────────────────────────────
bool FCathedral::IsOpenGround(float Xm, float Ym) const
{
	// Where the named places are, and the line Auren walks: east gate, plaza, nave, choir, west gate.
	auto Within = [&](float Cx, float Cy, float R) { return FMath::Square(Xm - Cx) + FMath::Square(Ym - Cy) < R * R; };
	if (FMath::Abs(Ym) < 75.0f) return true;                                  // the processional line and the nave
	if (FMath::Abs(Xm) < 250.0f && FMath::Abs(Ym) < 90.0f) return true;
	if (Within(950.0f, 0.0f, 250.0f) || Within(-1150.0f, 0.0f, 90.0f)) return true;   // plaza, west gate
	for (int32 sx = -1; sx <= 1; sx += 2)
		for (int32 sy = -1; sy <= 1; sy += 2)
			if (Within(sx * 800.0f, sy * 500.0f, 115.0f)) return true;         // the cloister gardens
	if (Ym > -264.0f && Ym < -236.0f && Xm > -360.0f && Xm < -200.0f) return true;  // the Ossuary ramp
	return Within(350.0f, -550.0f, 90.0f) || Within(-700.0f, -550.0f, 115.0f) || Within(-100.0f, -250.0f, 125.0f) ||
	       Within(-600.0f, 0.0f, 100.0f) || Within(200.0f, 550.0f, 95.0f) || Within(50.0f, -550.0f, 85.0f);
}

void FCathedral::ShatteredPrecinct(FDBDMeshBuilder& B, const FBox2D& Bounds) const
{
	// The houses of the holy city around the cathedral, broken open by the same catastrophe as Ashen Rise - but here it
	// was held: what broke off hangs in the air where the blow left it, and the dust has not settled (Frozen).
	constexpr float Cell = 52.0f;
	constexpr float Reach = 60.0f;
	const int32 X0 = FMath::FloorToInt((Bounds.Min.X / 100.0f - Reach) / Cell), X1 = FMath::CeilToInt((Bounds.Max.X / 100.0f + Reach) / Cell);
	const int32 Y0 = FMath::FloorToInt((Bounds.Min.Y / 100.0f - Reach) / Cell), Y1 = FMath::CeilToInt((Bounds.Max.Y / 100.0f + Reach) / Cell);
	for (int32 gx = X0; gx <= X1; ++gx)
	{
		for (int32 gy = Y0; gy <= Y1; ++gy)
		{
			FDBDRng R(gx, gy, Seed + 303);
			const float Xm = (gx + 0.5f) * Cell + R.Range(-6.0f, 6.0f);
			const float Ym = (gy + 0.5f) * Cell + R.Range(-6.0f, 6.0f);
			if (FMath::Abs(Xm) > 1110.0f || FMath::Abs(Ym) > 1110.0f) continue;   // inside the precinct wall
			if (IsOpenGround(Xm, Ym) || NearAuthored(M(Xm), M(Ym), M(30.0f))) continue;
			if (!R.Chance(0.75f)) continue;

			FDBDRuinSpec Ruin;
			const float W = R.Range(16.0f, 32.0f), D = R.Range(14.0f, 26.0f);
			Ruin.Base = FVector(M(Xm), M(Ym), M(HeightM(Xm, Ym)) - 40.0f);
			Ruin.Yaw = (R.Chance(0.5f) ? 90.0f : 0.0f) + R.Range(-2.0f, 2.0f);
			Ruin.Width = M(W);
			Ruin.Depth = M(D);
			Ruin.Floors = R.Int(3, 9);
			Ruin.FloorHeight = R.Range(430.0f, 520.0f);   // holy houses: tall storeys
			Ruin.Damage = R.Range(0.35f, 0.85f);
			Ruin.Frozen = R.Chance(0.75f) ? R.Range(0.5f, 1.1f) : 0.0f;
			Ruin.Col = Cold(R);
			Ruin.Seed = static_cast<uint32>(gx * 71933 + gy * 15485863 + Seed);
			Ruin.WallSection = R.Chance(0.6f) ? DBDSection::Stone : DBDSection::DarkStone;
			Ruin.SlabSection = DBDSection::Stone;
			B.RuinedBuilding(Ruin);
		}
	}
}

void FCathedral::ShrineDressing(FDBDMeshBuilder& B) const
{
	for (const FDBDShrineSpawn& S : Shrines)
	{
		if (!B.Visible(FVector(S.Pos.X, S.Pos.Y, 0), 1500)) continue;
		const FVector G = GroundAt(S.Pos.X, S.Pos.Y, -20.0f);
		B.Cylinder(DBDSection::Stone, G, 560, 500, 45, 20, DBDColor(200, 0, 0), true);
		B.Cylinder(DBDSection::Stone, G + FVector(0, 0, 45), 300, 250, 35, 14, DBDColor(210, 0, 0), true);
		for (int32 i = 0; i < 4; ++i)
		{
			const float A = i * PI * 0.5f + PI * 0.25f;
			B.Column(G + FVector(FMath::Cos(A) * 480, FMath::Sin(A) * 480, 45), 520, 32, DBDColor(210, 20, 0), 3 + i, 0.0f, true, true, 0.0f, 8);
		}
	}
}

void FCathedral::BuildBeacon(FDBDMeshBuilder& B) const
{
	// the Bell Tower's spire reads from across the precinct; a pale beam falls from the great oculus
	B.Cylinder(DBDSection::Beam, FVector(M(186.0f), 0, 0), M(6.0f), M(12.0f), M(120.0f), 18, DBDColor(255, 0, 0), false);
	for (int32 i = 0; i < 6; ++i)
	{
		FDBDRng R(i, 66, Seed);
		const FVector P(M(-160.0f + i * 62.0f), M(R.Range(-14.0f, 14.0f)), 0);
		B.Cylinder(DBDSection::Beam, P, M(2.5f), M(8.0f), M(110.0f), 12, DBDColor(255, 0, 0), false);
	}
}

TSharedRef<FDBDRegionDef> DBDMakeCathedral()
{
	return MakeShared<FCathedral>();
}
