#include "World/DBDMeshBuilder.h"
#include "World/DBDNoise.h"

// Ruined buildings and rubble for the wasteland regions (WASTELAND.md §2).

namespace
{
	constexpr float RuinWallThickness = 45.0f;
	constexpr float RuinSillHeight = 95.0f;
	constexpr float RuinHeadHeight = 75.0f;
	constexpr float RuinSlabThickness = 30.0f;
	constexpr float RuinBayWidth = 420.0f;

	/** One facade: a straight run of wall from Start along Dir (local, cm), its outward normal, and its bays. */
	struct FRuinFacade
	{
		FVector2D Start;
		FVector2D Dir;
		FVector2D Out;
		float Length = 0.0f;
		int32 Bays = 1;
	};
}

void FDBDMeshBuilder::RuinedBuilding(const FDBDRuinSpec& S)
{
	const float Height = S.Floors * S.FloorHeight;
	const float Reach = 0.5f * FMath::Sqrt(S.Width * S.Width + S.Depth * S.Depth) + Height * (FMath::Sin(FMath::DegreesToRadians(FMath::Abs(S.LeanDeg))) + S.Frozen * 0.6f) + 600.0f;
	if (!Visible(S.Base, Reach)) return;

	FDBDRng R(S.Seed * 2246822519U + 13U);
	const FQuat Yaw(FVector::UpVector, FMath::DegreesToRadians(S.Yaw));
	const FVector LeanAxis = FVector(-FMath::Sin(FMath::DegreesToRadians(S.LeanDir)), FMath::Cos(FMath::DegreesToRadians(S.LeanDir)), 0.0f);
	const FQuat Frame = Yaw * FQuat(LeanAxis, FMath::DegreesToRadians(S.LeanDeg));
	auto World = [&](const FVector& L) { return S.Base + Frame.RotateVector(L); };

	const float HW = S.Width * 0.5f, HD = S.Depth * 0.5f;
	FRuinFacade Facades[4] = {
		{FVector2D(-HW, -HD), FVector2D(1, 0), FVector2D(0, -1), S.Width},
		{FVector2D(HW, -HD), FVector2D(0, 1), FVector2D(1, 0), S.Depth},
		{FVector2D(HW, HD), FVector2D(-1, 0), FVector2D(0, 1), S.Width},
		{FVector2D(-HW, HD), FVector2D(0, -1), FVector2D(-1, 0), S.Depth},
	};
	for (FRuinFacade& F : Facades) F.Bays = FMath::Max(2, FMath::RoundToInt(F.Length / RuinBayWidth));

	// Where each bay breaks off, in floors (fractional: the top floor of a bay may be a stub). A jagged skyline, plus one
	// corner bitten out deep - the classic shape of a building that has been hit.
	const int32 BiteCorner = R.Int(0, 3);
	const float BiteDepth = S.Floors * S.Damage * R.Range(0.35f, 0.85f);
	TArray<float> Break[4];
	for (int32 f = 0; f < 4; ++f)
	{
		const FRuinFacade& F = Facades[f];
		Break[f].SetNum(F.Bays);
		float Walk = R.Range(0.0f, 1.0f);
		for (int32 b = 0; b < F.Bays; ++b)
		{
			Walk = FMath::Clamp(Walk + R.Range(-0.35f, 0.35f), 0.0f, 1.0f);   // neighbouring bays break at similar heights
			float Top = S.Floors * (1.0f - S.Damage * (0.25f + 0.75f * Walk));
			// the bite: strongest at the corner where this facade starts (f) or ends (f + 1)
			const float FromStart = static_cast<float>(b) / F.Bays, FromEnd = 1.0f - static_cast<float>(b + 1) / F.Bays;
			float Near = 0.0f;
			if (f == BiteCorner) Near = FMath::Max(Near, 1.0f - FromStart * 2.5f);
			if ((f + 1) % 4 == BiteCorner) Near = FMath::Max(Near, 1.0f - FromEnd * 2.5f);
			Top -= BiteDepth * FMath::Clamp(Near, 0.0f, 1.0f);
			Break[f][b] = FMath::Clamp(Top, 0.4f, static_cast<float>(S.Floors));
		}
	}

	// A broken piece above the break line: gone, or (Frozen) hanging where the blast left it.
	auto Piece = [&](int32 Section, const FVector& LocalCenter, const FVector& Half, const FQuat& LocalRot, float FloorsAbove, uint32 Seed)
	{
		if (FloorsAbove <= 0.0f)
		{
			Box(Section, World(LocalCenter), Half, Frame * LocalRot, S.Col, 0.03f, Seed);
			return;
		}
		if (S.Frozen <= 0.0f) return;
		FDBDRng P(Seed * 747796405U + 1U);
		if (!P.Chance(0.55f)) return;
		const FVector Out2D = FVector(LocalCenter.X, LocalCenter.Y, 0.0f).GetSafeNormal();
		const float Lift = S.Frozen * S.FloorHeight * (0.6f + FloorsAbove * P.Range(0.5f, 1.2f));
		const FVector Offset = Out2D * Lift * P.Range(0.4f, 1.1f) + FVector(0, 0, Lift * P.Range(0.3f, 0.9f));
		const FQuat Tumble(FVector(P.Range(-1, 1), P.Range(-1, 1), P.Range(-0.3f, 0.3f)).GetSafeNormal(), FMath::DegreesToRadians(P.Range(8.0f, 40.0f) * S.Frozen));
		Box(Section, World(LocalCenter + Offset), Half * P.Range(0.6f, 1.0f), Frame * Tumble * LocalRot, S.Col, 0.12f, Seed);
	};

	const FColor Glow = DBDColor(255, 255, 0);
	for (int32 f = 0; f < 4; ++f)
	{
		const FRuinFacade& F = Facades[f];
		const FQuat FacadeRot(FVector::UpVector, FMath::Atan2(F.Dir.Y, F.Dir.X));
		const float Bay = F.Length / F.Bays;
		const float PierW = Bay * 0.42f;
		auto At = [&](float Along, float Z) { const FVector2D P = F.Start + F.Dir * Along; return FVector(P.X, P.Y, Z); };
		const int32 DoorBay = (f == 0) ? F.Bays / 2 : -1;

		for (int32 k = 0; k < S.Floors; ++k)
		{
			const float Z0 = k * S.FloorHeight;
			const uint32 Sd = S.Seed * 131 + f * 4099 + k * 97;
			// Bands run unbroken across the bays still standing at this floor (fewer boxes), and are cut where a bay is gone.
			int32 RunStart = -1;
			auto FlushRun = [&](int32 RunEnd)   // bays [RunStart, RunEnd)
			{
				if (RunStart < 0 || RunEnd <= RunStart) return;
				const float A = RunStart * Bay, B = RunEnd * Bay;
				const float SillZ = (k == 0 && DoorBay >= RunStart && DoorBay < RunEnd) ? 0.0f : RuinSillHeight;
				if (SillZ > 0.0f)
				{
					Piece(S.WallSection, At((A + B) * 0.5f, Z0 + RuinSillHeight * 0.5f), FVector((B - A) * 0.5f, RuinWallThickness * 0.5f, RuinSillHeight * 0.5f), FacadeRot, 0.0f, Sd + RunStart);
				}
				Piece(S.WallSection, At((A + B) * 0.5f, Z0 + S.FloorHeight - RuinHeadHeight * 0.5f), FVector((B - A) * 0.5f, RuinWallThickness * 0.5f, RuinHeadHeight * 0.5f), FacadeRot, 0.0f, Sd + 50 + RunStart);
				RunStart = -1;
			};
			for (int32 b = 0; b < F.Bays; ++b)
			{
				const float Above = static_cast<float>(k + 1) - Break[f][b];   // > 0: this floor of this bay is (at least partly) gone
				const float Mid = (b + 0.5f) * Bay;
				const float PierCentre = b * Bay + PierW * 0.5f;
				const float WindowH = S.FloorHeight - RuinSillHeight - RuinHeadHeight;
				if (Above <= 0.0f)
				{
					if (RunStart < 0) RunStart = b;
					Piece(S.WallSection, At(PierCentre, Z0 + RuinSillHeight + WindowH * 0.5f), FVector(PierW * 0.5f, RuinWallThickness * 0.5f, WindowH * 0.5f), FacadeRot, 0.0f, Sd + 100 + b);
					// a fire behind this window
					if (S.Burning > 0.0f && b != DoorBay && FDBDRng(Sd, b, 77).Chance(S.Burning))
					{
						const FVector2D In = F.Start + F.Dir * (Mid + PierW * 0.5f) - F.Out * (RuinWallThickness + 60.0f);
						Box(DBDSection::Glow, World(FVector(In.X, In.Y, Z0 + RuinSillHeight + WindowH * 0.45f)), FVector((Bay - PierW) * 0.45f, 8.0f, WindowH * 0.42f), Frame * FacadeRot, Glow, 0.0f, Sd + 200 + b);
					}
					continue;
				}
				FlushRun(b);
				if (Above < 1.0f)
				{
					// the stub: the sill and a pier broken off at a ragged height, rebar sticking out of it
					FDBDRng P(Sd, b, 31);
					const float StubH = S.FloorHeight * (1.0f - Above) * P.Range(0.5f, 1.0f);
					Box(S.WallSection, World(At(Mid, Z0 + StubH * 0.5f)), FVector(Bay * 0.5f * P.Range(0.5f, 1.0f), RuinWallThickness * 0.5f, StubH * 0.5f), Frame * FacadeRot, S.Col, 0.25f, Sd + 300 + b);
					if (P.Chance(0.6f))
					{
						for (int32 r = 0; r < 2; ++r)
						{
							const FVector Root = At(Mid + P.Range(-Bay * 0.3f, Bay * 0.3f), Z0 + StubH - 10.0f);
							const FVector Tip = Root + FVector(F.Out.X * P.Range(10.0f, 50.0f), F.Out.Y * P.Range(10.0f, 50.0f), P.Range(60.0f, 160.0f));
							Strut(DBDSection::DarkStone, World(Root), World(Tip), 3.0f, 2.0f, 3, DBDColor(60, 0, 20), Sd + 400 + r);
						}
					}
				}
				// the rest of this floor's bay (and every floor above it) is gone - or, frozen, hanging in the air
				Piece(S.WallSection, At(Mid, Z0 + S.FloorHeight * 0.5f), FVector(Bay * 0.5f, RuinWallThickness * 0.5f, S.FloorHeight * 0.5f), FacadeRot, Above, Sd + 500 + b);
			}
			FlushRun(F.Bays);
		}
		// the last pier closes the facade at its far corner
		Piece(S.WallSection, At(F.Length - PierW * 0.25f, Break[f].Last() * S.FloorHeight * 0.5f), FVector(PierW * 0.25f, RuinWallThickness * 0.5f, Break[f].Last() * S.FloorHeight * 0.5f), FacadeRot, 0.0f, S.Seed + f * 7);
	}

	// Floors: whole while every wall around them stands; at the break, one end drops and the slab hangs.
	float LowestBreak = static_cast<float>(S.Floors);
	float MeanBreak = 0.0f;
	int32 NB = 0;
	for (const TArray<float>& Fb : Break) for (const float Bk : Fb) { LowestBreak = FMath::Min(LowestBreak, Bk); MeanBreak += Bk; ++NB; }
	MeanBreak /= FMath::Max(NB, 1);
	for (int32 k = 1; k <= S.Floors; ++k)
	{
		const float Z = k * S.FloorHeight;
		const FVector Half(HW - RuinWallThickness, HD - RuinWallThickness, RuinSlabThickness * 0.5f);
		if (k <= FMath::FloorToInt(LowestBreak))
		{
			if (k < S.Floors || S.Damage < 0.15f) Box(S.SlabSection, World(FVector(0, 0, Z)), Half, Frame, S.Col, 0.0f, S.Seed + 600 + k);
		}
		else if (k <= FMath::CeilToInt(MeanBreak))
		{
			FDBDRng P(S.Seed, k, 61);
			const float Tilt = P.Range(10.0f, 28.0f) * P.Sign();
			const FQuat Hang(P.Chance(0.5f) ? FVector::ForwardVector : FVector::RightVector, FMath::DegreesToRadians(Tilt));
			Box(S.SlabSection, World(FVector(0, 0, Z - S.FloorHeight * 0.35f)), Half * FVector(P.Range(0.6f, 0.95f), P.Range(0.6f, 0.95f), 1.0f), Frame * Hang, S.Col, 0.05f, S.Seed + 700 + k);
		}
		else
		{
			Piece(S.SlabSection, FVector(0, 0, Z), Half * 0.8f, FQuat::Identity, static_cast<float>(k) - MeanBreak, S.Seed + 800 + k);
		}
	}

	// What fell: a skirt of blocks around the foot, heavier the more of it came down.
	const int32 Blocks = FMath::RoundToInt(4 + S.Damage * 18 * (S.Width + S.Depth) / 3000.0f);
	for (int32 i = 0; i < Blocks; ++i)
	{
		const float A = R.Range(0.0f, 2.0f * PI);
		const float D = R.Range(0.45f, 0.95f);
		const FVector L(FMath::Cos(A) * (HW + 250.0f) * D * 1.2f, FMath::Sin(A) * (HD + 250.0f) * D * 1.2f, R.Range(20.0f, 90.0f));
		BoxYaw(S.WallSection, S.Base + Yaw.RotateVector(L), FVector(R.Range(60, 200), R.Range(50, 160), R.Range(30, 90)), R.Range(0, 360), S.Col, 0.3f, S.Seed + 900 + i);
	}
}

void FDBDMeshBuilder::SmokeColumn(const FVector& Base, float Height, float Radius, uint32 Seed)
{
	// Translucent: a puff built twice (by two chunks it overlaps) would show twice as thick. The whole column belongs to
	// the chunk that holds its base, and is built without the clip.
	if (!InClip(FVector2D(Base.X, Base.Y))) return;
	TGuardValue<bool> NoClip(bClip, false);
	FDBDRng R(Seed * 2654435761U + 11U);
	// Overlapping blobs, widening as they rise and leaning downwind; thick and lit by the fire at the foot, thinning out above.
	const FVector Wind = FVector(R.Range(0.15f, 0.35f), R.Range(0.05f, 0.2f), 0.0f);
	const int32 Puffs = 9;
	for (int32 i = 0; i < Puffs; ++i)
	{
		const float T = static_cast<float>(i) / (Puffs - 1);
		const float Z = Height * FMath::Pow(T, 1.15f);
		const float Rad = Radius * (0.8f + 2.6f * T) * R.Range(0.85f, 1.15f);
		const FVector C = Base + FVector(0, 0, Z) + Wind * Z + FVector(R.Range(-0.2f, 0.2f), R.Range(-0.2f, 0.2f), 0.0f) * Rad;
		const uint8 Density = static_cast<uint8>(255.0f * FMath::Pow(1.0f - T, 1.3f) * 0.9f + 20.0f);
		const uint8 Fire = static_cast<uint8>(255.0f * FMath::Clamp(1.0f - T * 4.0f, 0.0f, 1.0f));
		Ellipsoid(DBDSection::Smoke, C, FVector(Rad, Rad, Rad * 0.8f), FQuat(FVector::UpVector, R.Range(0.0f, 2.0f * PI)), 10, 6, FColor(0, Fire, Density, 255), 0.25f, Seed + i);
	}
}

void FDBDMeshBuilder::RubbleHeap(const FVector& Base, float Radius, float Height, FColor Col, uint32 Seed, int32 Section)
{
	if (!Visible(Base, Radius + 200.0f)) return;
	FDBDRng R(Seed * 2654435761U + 3U);
	// pancaked floors: a few big tilted slabs, then blocks piled over them
	const int32 Slabs = R.Int(2, 4);
	for (int32 i = 0; i < Slabs; ++i)
	{
		const FQuat Q = FQuat(FVector::UpVector, R.Range(0.0f, 2.0f * PI)) * FQuat(FVector::ForwardVector, FMath::DegreesToRadians(R.Range(-18.0f, 18.0f)));
		Box(Section, Base + FVector(R.Range(-0.3f, 0.3f) * Radius, R.Range(-0.3f, 0.3f) * Radius, Height * (0.15f + 0.25f * i)),
		    FVector(Radius * R.Range(0.45f, 0.75f), Radius * R.Range(0.35f, 0.6f), 22.0f), Q, Col, 0.04f, Seed + i);
	}
	const int32 Blocks = FMath::RoundToInt(Radius / 60.0f);
	for (int32 i = 0; i < Blocks; ++i)
	{
		const float A = R.Range(0.0f, 2.0f * PI), D = FMath::Sqrt(R.Float()) * Radius;
		const float Z = Height * (1.0f - D / Radius) * R.Range(0.4f, 1.0f);
		BoxYaw(Section, Base + FVector(FMath::Cos(A) * D, FMath::Sin(A) * D, Z), FVector(R.Range(50, 170), R.Range(40, 130), R.Range(30, 90)), R.Range(0, 360), Col, 0.3f, Seed + 100 + i);
	}
}
