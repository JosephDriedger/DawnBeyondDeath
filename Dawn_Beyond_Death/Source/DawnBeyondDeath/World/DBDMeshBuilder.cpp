#include "World/DBDMeshBuilder.h"

namespace
{
	FORCEINLINE FVector2D PlanarUV(const FVector& P) { return FVector2D(P.X, P.Y) * 0.001f; }
}

void FDBDMeshBuilder::AddTriIndices(FDBDSectionData& D, int32 A, int32 B, int32 C)
{
	// Vertices are authored counter-clockwise from outside (right-handed); Unreal's front face is the opposite winding.
	D.Tris.Add(A);
	D.Tris.Add(C);
	D.Tris.Add(B);
}

void FDBDMeshBuilder::Tri(int32 S, const FVector& A, const FVector& B, const FVector& C, FColor Col)
{
	FDBDSectionData& D = Sections[S];
	const FVector N = FVector::CrossProduct(B - A, C - A).GetSafeNormal();
	const int32 I = D.Verts.Num();
	D.Verts.Add(A); D.Verts.Add(B); D.Verts.Add(C);
	for (int32 k = 0; k < 3; ++k)
	{
		D.Normals.Add(N);
		D.Colors.Add(Col);
	}
	D.UVs.Add(PlanarUV(A)); D.UVs.Add(PlanarUV(B)); D.UVs.Add(PlanarUV(C));
	AddTriIndices(D, I, I + 1, I + 2);
}

void FDBDMeshBuilder::Quad(int32 S, const FVector& A, const FVector& B, const FVector& C, const FVector& Dv, FColor Col)
{
	// A corner that sits on the one before it (the tip of a cone, a wall that closes to a point) makes half the quad a
	// zero-area triangle, which the physics cook reports as a bad triangle. Drop the repeated corner: three left is one triangle.
	const FVector Corners[4] = {A, B, C, Dv};
	FVector Kept[4];
	int32 KeptCount = 0;
	for (int32 k = 0; k < 4; ++k)
	{
		if (!Corners[k].Equals(Corners[(k + 3) % 4], 0.01f)) Kept[KeptCount++] = Corners[k];
	}
	if (KeptCount < 3) return;
	if (KeptCount == 3)
	{
		Tri(S, Kept[0], Kept[1], Kept[2], Col);
		return;
	}

	FDBDSectionData& D = Sections[S];
	FVector N = FVector::CrossProduct(B - A, C - A);
	if (N.SizeSquared() < 1e-6f)
	{
		N = FVector::CrossProduct(C - A, Dv - A);
	}
	N = N.GetSafeNormal();
	const int32 I = D.Verts.Num();
	D.Verts.Add(A); D.Verts.Add(B); D.Verts.Add(C); D.Verts.Add(Dv);
	for (int32 k = 0; k < 4; ++k)
	{
		D.Normals.Add(N);
		D.Colors.Add(Col);
	}
	D.UVs.Add(PlanarUV(A)); D.UVs.Add(PlanarUV(B)); D.UVs.Add(PlanarUV(C)); D.UVs.Add(PlanarUV(Dv));
	AddTriIndices(D, I, I + 1, I + 2);
	AddTriIndices(D, I, I + 2, I + 3);
}

void FDBDMeshBuilder::Hex(int32 S, const FVector V[8], FColor Col)
{
	Quad(S, V[0], V[3], V[2], V[1], Col);   // bottom
	Quad(S, V[4], V[5], V[6], V[7], Col);   // top
	Quad(S, V[0], V[1], V[5], V[4], Col);   // -Y
	Quad(S, V[3], V[7], V[6], V[2], Col);   // +Y
	Quad(S, V[0], V[4], V[7], V[3], Col);   // -X
	Quad(S, V[1], V[2], V[6], V[5], Col);   // +X
}

void FDBDMeshBuilder::Box(int32 S, const FVector& Center, const FVector& Half, const FQuat& Rot, FColor Col, float Jitter, uint32 Seed)
{
	if (!Visible(Center, Half.Size()))
	{
		return;
	}
	FDBDRng R(Seed * 2654435761U + 7U);
	FVector V[8];
	static const int32 Sx[8] = {-1, 1, 1, -1, -1, 1, 1, -1};
	static const int32 Sy[8] = {-1, -1, 1, 1, -1, -1, 1, 1};
	static const int32 Sz[8] = {-1, -1, -1, -1, 1, 1, 1, 1};
	for (int32 i = 0; i < 8; ++i)
	{
		FVector L(Sx[i] * Half.X, Sy[i] * Half.Y, Sz[i] * Half.Z);
		if (Jitter > 0.0f)
		{
			L += FVector(R.Range(-1, 1), R.Range(-1, 1), R.Range(-1, 1)) * Half * Jitter;
		}
		V[i] = Center + Rot.RotateVector(L);
	}
	Hex(S, V, Col);
}

void FDBDMeshBuilder::Cylinder(int32 S, const FVector& Base, float RadiusBottom, float RadiusTop, float Height, int32 Sides, FColor Col,
                               bool bCapTop, float Jitter, uint32 Seed)
{
	if (!Visible(Base + FVector(0, 0, Height * 0.5f), FMath::Max(RadiusBottom, RadiusTop) + Height * 0.5f))
	{
		return;
	}
	FDBDRng R(Seed * 2246822519U + 3U);
	TArray<FVector> Bot, Top;
	for (int32 i = 0; i < Sides; ++i)
	{
		const float A = 2.0f * PI * i / Sides;
		const float Jb = 1.0f + (Jitter > 0 ? R.Range(-Jitter, Jitter) : 0.0f);
		const float Jt = 1.0f + (Jitter > 0 ? R.Range(-Jitter, Jitter) : 0.0f);
		Bot.Add(Base + FVector(FMath::Cos(A) * RadiusBottom * Jb, FMath::Sin(A) * RadiusBottom * Jb, 0));
		Top.Add(Base + FVector(FMath::Cos(A) * RadiusTop * Jt, FMath::Sin(A) * RadiusTop * Jt, Height));
	}
	for (int32 i = 0; i < Sides; ++i)
	{
		const int32 j = (i + 1) % Sides;
		Quad(S, Bot[i], Bot[j], Top[j], Top[i], Col);
	}
	if (bCapTop && RadiusTop > 0.0f)
	{
		const FVector C = Base + FVector(0, 0, Height);
		for (int32 i = 0; i < Sides; ++i)
		{
			Tri(S, C, Top[i], Top[(i + 1) % Sides], Col);
		}
	}
}

void FDBDMeshBuilder::Ellipsoid(int32 S, const FVector& Center, const FVector& Radii, const FQuat& Rot, int32 Segments, int32 Rings, FColor Col,
                                float Noise, uint32 Seed, bool bFlatBottom)
{
	if (!Visible(Center, Radii.GetMax()))
	{
		return;
	}
	FDBDSectionData& D = Sections[S];
	FDBDRng R(Seed * 3266489917U + 11U);
	const int32 Base = D.Verts.Num();
	const float Phase = R.Range(0, 100);
	for (int32 r = 0; r <= Rings; ++r)
	{
		const float V = static_cast<float>(r) / Rings;
		const float Phi = PI * V;           // 0 top .. PI bottom
		for (int32 s = 0; s < Segments; ++s)
		{
			const float Th = 2.0f * PI * s / Segments;
			FVector U(FMath::Sin(Phi) * FMath::Cos(Th), FMath::Sin(Phi) * FMath::Sin(Th), FMath::Cos(Phi));
			float K = 1.0f;
			if (Noise > 0.0f)
			{
				K += Noise * DBDNoise::Value2D(U.X * 2.3f + Phase, U.Y * 2.3f + U.Z * 1.7f, static_cast<int32>(Seed));
			}
			FVector L = FVector(U.X * Radii.X, U.Y * Radii.Y, U.Z * Radii.Z) * K;
			if (bFlatBottom && L.Z < -Radii.Z * 0.35f)
			{
				L.Z = -Radii.Z * 0.35f;
			}
			const FVector P = Center + Rot.RotateVector(L);
			const FVector Nrm = Rot.RotateVector(FVector(U.X / Radii.X, U.Y / Radii.Y, U.Z / Radii.Z)).GetSafeNormal();
			D.Verts.Add(P);
			D.Normals.Add(Nrm);
			D.Colors.Add(Col);
			D.UVs.Add(PlanarUV(P));
		}
	}
	for (int32 r = 0; r < Rings; ++r)
	{
		for (int32 s = 0; s < Segments; ++s)
		{
			const int32 s2 = (s + 1) % Segments;
			const int32 A = Base + r * Segments + s;
			const int32 B = Base + r * Segments + s2;
			const int32 C = Base + (r + 1) * Segments + s2;
			const int32 Dd = Base + (r + 1) * Segments + s;
			// ring r is above ring r+1; ccw from outside = A, Dd, C, B (Th increases ccw seen from above)
			// The rings at the poles are a point: at the top A and B are one place, at the bottom Dd and C are, so the triangle
			// that uses both is flat there (these were the other way round: a flat triangle at each pole and a hole where the real one was).
			if (r < Rings - 1) AddTriIndices(D, A, Dd, C);
			if (r > 0) AddTriIndices(D, A, C, B);
		}
	}
}

void FDBDMeshBuilder::Tube(int32 S, const TArray<FVector>& Pts, const TArray<float>& Radii, int32 Sides, FColor Col, float Jitter, uint32 Seed,
                           bool bCapStart, bool bCapEnd)
{
	if (Pts.Num() < 2)
	{
		return;
	}
	FVector Centre = FVector::ZeroVector;
	float MaxR = 0.0f;
	for (int32 i = 0; i < Pts.Num(); ++i)
	{
		Centre += Pts[i] / Pts.Num();
	}
	for (const FVector& P : Pts) MaxR = FMath::Max(MaxR, FVector::Dist(P, Centre));
	if (!Visible(Centre, MaxR + 500.0f))
	{
		return;
	}
	FDBDSectionData& D = Sections[S];
	FDBDRng R(Seed * 668265263U + 5U);
	const int32 Base = D.Verts.Num();
	FVector PrevA = FVector::ZeroVector;
	for (int32 i = 0; i < Pts.Num(); ++i)
	{
		FVector T;
		if (i == 0) T = Pts[1] - Pts[0];
		else if (i == Pts.Num() - 1) T = Pts[i] - Pts[i - 1];
		else T = Pts[i + 1] - Pts[i - 1];
		T = T.GetSafeNormal();
		FVector Up = FMath::Abs(T.Z) < 0.95f ? FVector::UpVector : FVector::ForwardVector;
		FVector A = FVector::CrossProduct(T, Up).GetSafeNormal();
		FVector B = FVector::CrossProduct(T, A).GetSafeNormal();
		for (int32 s = 0; s < Sides; ++s)
		{
			const float Ang = 2.0f * PI * s / Sides;
			const float K = 1.0f + (Jitter > 0 ? R.Range(-Jitter, Jitter) : 0.0f);
			const FVector Dir = (A * FMath::Cos(Ang) + B * FMath::Sin(Ang));
			D.Verts.Add(Pts[i] + Dir * Radii[FMath::Min(i, Radii.Num() - 1)] * K);
			D.Normals.Add(Dir);
			D.Colors.Add(Col);
			D.UVs.Add(PlanarUV(Pts[i]));
		}
	}
	for (int32 i = 0; i < Pts.Num() - 1; ++i)
	{
		for (int32 s = 0; s < Sides; ++s)
		{
			const int32 s2 = (s + 1) % Sides;
			const int32 A0 = Base + i * Sides + s;
			const int32 B0 = Base + i * Sides + s2;
			const int32 C0 = Base + (i + 1) * Sides + s2;
			const int32 D0 = Base + (i + 1) * Sides + s;
			// ring order (A x B) points along -T?  verified visually: outward-facing with this winding
			AddTriIndices(D, A0, B0, C0);
			AddTriIndices(D, A0, C0, D0);
		}
	}
	auto Cap = [&](int32 RingIdx, bool bEnd)
	{
		const FVector C = Pts[RingIdx];
		const FVector T = bEnd ? (Pts[RingIdx] - Pts[RingIdx - 1]).GetSafeNormal() : (Pts[0] - Pts[1]).GetSafeNormal();
		const int32 CI = D.Verts.Num();
		D.Verts.Add(C); D.Normals.Add(T); D.Colors.Add(Col); D.UVs.Add(PlanarUV(C));
		for (int32 s = 0; s < Sides; ++s)
		{
			const int32 s2 = (s + 1) % Sides;
			const int32 R0 = Base + RingIdx * Sides + s;
			const int32 R1 = Base + RingIdx * Sides + s2;
			if (bEnd) AddTriIndices(D, CI, R1, R0); else AddTriIndices(D, CI, R0, R1);
		}
	};
	if (bCapEnd) Cap(Pts.Num() - 1, true);
	if (bCapStart) Cap(0, false);
}

void FDBDMeshBuilder::Strut(int32 S, const FVector& A, const FVector& B, float RadiusA, float RadiusB, int32 Sides, FColor Col, uint32 Seed)
{
	TArray<FVector> P;
	P.Add(A);
	P.Add(B);
	TArray<float> Rd;
	Rd.Add(RadiusA);
	Rd.Add(RadiusB);
	Tube(S, P, Rd, Sides, Col, 0.0f, Seed, false, true);
}

// ─────────────────────────────────────────────────────────────────────────────
// architecture
// ─────────────────────────────────────────────────────────────────────────────
void FDBDMeshBuilder::Column(const FVector& Base, float Height, float Radius, FColor Col, uint32 Seed, float Broken, bool bCapital, bool bPlinth,
                             float LeanDeg, int32 Sides, int32 Section)
{
	if (!Visible(Base, Height + Radius * 3.0f))
	{
		return;
	}
	FDBDRng R(Seed * 374761393U + 13U);
	const float Lean = FMath::DegreesToRadians(LeanDeg);
	const float LeanAz = R.Range(0, 2 * PI);
	const FQuat Q = LeanDeg != 0.0f ? FQuat(FVector(-FMath::Sin(LeanAz), FMath::Cos(LeanAz), 0), Lean) : FQuat::Identity;
	auto P = [&](const FVector& L) { return Base + Q.RotateVector(L); };

	float H = Height;
	float ZBase = 0.0f;
	if (bPlinth)
	{
		const float PH = Radius * 0.55f;
		const float PW = Radius * 1.35f;
		FVector V[8];
		static const int32 Sx[8] = {-1, 1, 1, -1, -1, 1, 1, -1};
		static const int32 Sy[8] = {-1, -1, 1, 1, -1, -1, 1, 1};
		static const int32 Sz[8] = {0, 0, 0, 0, 1, 1, 1, 1};
		for (int32 i = 0; i < 8; ++i)
		{
			V[i] = P(FVector(Sx[i] * PW, Sy[i] * PW, Sz[i] * PH - 20.0f));
		}
		Hex(Section, V, Col);
		ZBase = PH;
		H -= PH;
	}
	const float Cut = Broken > 0.0f ? FMath::Clamp(1.0f - Broken * R.Range(0.55f, 1.0f), 0.08f, 1.0f) : 1.0f;
	const float ShaftH = H * Cut;
	const int32 Rings = 5;
	TArray<TArray<FVector>> Ring;
	for (int32 r = 0; r <= Rings; ++r)
	{
		const float T = static_cast<float>(r) / Rings;
		const float Rad = Radius * FMath::Lerp(1.0f, 0.86f, T) * (1.0f + 0.05f * FMath::Sin(T * PI));   // entasis
		TArray<FVector> Pts;
		for (int32 s = 0; s < Sides; ++s)
		{
			const float A = 2.0f * PI * s / Sides;
			const float Flute = 1.0f - 0.035f * ((s & 1) ? 1.0f : 0.0f);
			float Z = ZBase + ShaftH * T;
			if (r == Rings && Broken > 0.0f)
			{
				Z -= R.Range(0.0f, Radius * 1.6f) * (0.4f + Broken);    // jagged fracture
			}
			Pts.Add(P(FVector(FMath::Cos(A) * Rad * Flute, FMath::Sin(A) * Rad * Flute, Z)));
		}
		Ring.Add(Pts);
	}
	for (int32 r = 0; r < Rings; ++r)
	{
		for (int32 s = 0; s < Sides; ++s)
		{
			const int32 s2 = (s + 1) % Sides;
			Quad(Section, Ring[r][s], Ring[r][s2], Ring[r + 1][s2], Ring[r + 1][s], Col);
		}
	}
	// cap
	{
		FVector C = FVector::ZeroVector;
		for (const FVector& V : Ring[Rings]) C += V / Sides;
		for (int32 s = 0; s < Sides; ++s)
		{
			Tri(Section, C, Ring[Rings][s], Ring[Rings][(s + 1) % Sides], Col);
		}
	}
	if (bCapital && Broken < 0.25f)
	{
		const float CH = Radius * 0.5f;
		const float CW = Radius * 1.4f;
		const float Z0 = ZBase + ShaftH;
		FVector V[8];
		static const int32 Sx[8] = {-1, 1, 1, -1, -1, 1, 1, -1};
		static const int32 Sy[8] = {-1, -1, 1, 1, -1, -1, 1, 1};
		static const int32 Sz[8] = {0, 0, 0, 0, 1, 1, 1, 1};
		for (int32 i = 0; i < 8; ++i)
		{
			const float W = Sz[i] ? CW : CW * 0.78f;
			V[i] = P(FVector(Sx[i] * W, Sy[i] * W, Z0 + Sz[i] * CH));
		}
		Hex(Section, V, Col);
	}
}

void FDBDMeshBuilder::Arch(const FVector& Base, float YawDeg, float Span, float Rise, float PierHeight, float PierWidth, float Depth, float Thickness,
                           FColor Col, uint32 Seed, float Missing, float Drop, bool bPointed, int32 Blocks, int32 Section)
{
	const float Reach = Span + PierWidth * 2 + Rise + PierHeight + Depth;
	if (!Visible(Base, Reach))
	{
		return;
	}
	FDBDRng R(Seed * 1274126177U + 17U);
	const FQuat Q(FVector::UpVector, FMath::DegreesToRadians(YawDeg));
	auto P = [&](float X, float Y, float Z) { return Base + Q.RotateVector(FVector(X, Y, Z)); };

	// piers
	for (int32 side = -1; side <= 1; side += 2)
	{
		const float Cx = side * (Span * 0.5f + PierWidth * 0.5f);
		Box(Section, P(Cx, 0, PierHeight * 0.5f), FVector(PierWidth * 0.5f, Depth * 0.5f, PierHeight * 0.5f), Q, Col, 0.02f, Seed + side + 5);
	}
	// arch ring
	const float Rx = Span * 0.5f;
	auto Curve = [&](float T, float Off, float& X, float& Z)
	{
		// T in [0,1] left -> right springing to springing
		const float A = PI * (1.0f - T);
		const float Cs = FMath::Cos(A);
		X = Cs * (Rx + Off);
		if (bPointed)
		{
			const float U = FMath::Clamp(FMath::Abs(Cs), 0.0f, 1.0f);
			Z = (Rise + Off) * (1.0f - FMath::Pow(U, 1.25f)) * 1.0f;
		}
		else
		{
			Z = FMath::Sin(A) * (Rise + Off);
		}
		Z += PierHeight;
	};
	for (int32 i = 0; i < Blocks; ++i)
	{
		const float T0 = static_cast<float>(i) / Blocks;
		const float T1 = static_cast<float>(i + 1) / Blocks;
		const float Crown = 1.0f - FMath::Abs((T0 + T1) - 1.0f);   // 1 at the crown, 0 at the springing
		if (R.Chance(Missing * (0.35f + 0.9f * Crown)))
		{
			continue;
		}
		float X0, Z0, X1, Z1, X2, Z2, X3, Z3;
		Curve(T0, 0.0f, X0, Z0);
		Curve(T1, 0.0f, X1, Z1);
		Curve(T0, Thickness, X2, Z2);
		Curve(T1, Thickness, X3, Z3);
		const float Slump = Drop > 0.0f ? R.Range(0, Drop) * (0.4f + Crown) : 0.0f;
		const float Skew = Drop > 0.0f ? R.Range(-Drop, Drop) * 0.3f : 0.0f;
		const float Hy = Depth * 0.5f;
		FVector V[8] = {
			P(X0, -Hy, Z0 - Slump), P(X1, -Hy, Z1 - Slump), P(X1 + Skew, Hy, Z1 - Slump), P(X0 + Skew, Hy, Z0 - Slump),
			P(X2, -Hy, Z2 - Slump), P(X3, -Hy, Z3 - Slump), P(X3 + Skew, Hy, Z3 - Slump), P(X2 + Skew, Hy, Z2 - Slump)};
		// order needs bottom face = inner face (ccw from outside looking at the inner side)
		FVector W[8] = {V[0], V[3], V[2], V[1], V[4], V[7], V[6], V[5]};
		(void)W;
		Hex(Section, V, Col);
	}
}

void FDBDMeshBuilder::Wall(const FVector& A, const FVector& B, float Height, float Thickness, FColor Col, uint32 Seed, float Ragged, int32 Section)
{
	const FVector Mid = (A + B) * 0.5f;
	const float Len = FVector::Dist2D(A, B);
	if (!Visible(Mid, Len * 0.5f + Height))
	{
		return;
	}
	FDBDRng R(Seed * 2654435761U + 23U);
	const FVector Dir = (B - A).GetSafeNormal2D();
	const float Yaw = FMath::RadiansToDegrees(FMath::Atan2(Dir.Y, Dir.X));
	const int32 Segs = FMath::Max(1, FMath::CeilToInt(Len / 300.0f));
	for (int32 i = 0; i < Segs; ++i)
	{
		const float T0 = static_cast<float>(i) / Segs;
		const float T1 = static_cast<float>(i + 1) / Segs;
		const FVector P0 = FMath::Lerp(A, B, T0);
		const FVector P1 = FMath::Lerp(A, B, T1);
		const float H = Height * (1.0f - Ragged * R.Range(0.0f, 0.9f));
		const FVector C = (P0 + P1) * 0.5f + FVector(0, 0, H * 0.5f - 40.0f);
		BoxYaw(Section, C, FVector((P1 - P0).Size2D() * 0.5f, Thickness * 0.5f, H * 0.5f + 40.0f), Yaw, Col, Ragged * 0.05f, Seed + i);
	}
}

void FDBDMeshBuilder::Stairs(const FVector& Base, float YawDeg, int32 Steps, float Width, float Rise, float Run, FColor Col, int32 Section)
{
	if (!Visible(Base, Steps * Run + Width))
	{
		return;
	}
	const FQuat Q(FVector::UpVector, FMath::DegreesToRadians(YawDeg));
	for (int32 i = 0; i < Steps; ++i)
	{
		const float H = Rise * (i + 1);
		Box(Section, Base + Q.RotateVector(FVector(Run * (i + 0.5f), 0, H * 0.5f - 30.0f)), FVector(Run * 0.5f, Width * 0.5f, H * 0.5f + 30.0f), Q, Col);
	}
}

void FDBDMeshBuilder::Vault(const FVector& Base, float YawDeg, float Length, float Span, float Rise, float Thickness, FColor Col, uint32 Seed, int32 Ribs,
                            int32 Section)
{
	if (!Visible(Base, Length * 0.5f + Span))
	{
		return;
	}
	const FQuat Q(FVector::UpVector, FMath::DegreesToRadians(YawDeg));
	auto P = [&](float X, float Y, float Z) { return Base + Q.RotateVector(FVector(X, Y, Z)); };
	const int32 Arc = 10;
	const int32 Len = FMath::Max(2, Ribs * 2);
	const float Rx = Span * 0.5f;
	for (int32 l = 0; l < Len; ++l)
	{
		const float Y0 = -Length * 0.5f + Length * l / Len;
		const float Y1 = -Length * 0.5f + Length * (l + 1) / Len;
		const bool bRib = (l % 2) == 0;
		const float Th = bRib ? Thickness * 1.6f : Thickness;
		for (int32 a = 0; a < Arc; ++a)
		{
			const float A0 = PI * (1.0f - static_cast<float>(a) / Arc);
			const float A1 = PI * (1.0f - static_cast<float>(a + 1) / Arc);
			auto Pt = [&](float Ang, float Off, float Y)
			{
				return P(FMath::Cos(Ang) * (Rx + Off), Y, FMath::Sin(Ang) * (Rise + Off));
			};
			// inner surface faces down/inward, outer up
			Quad(Section, Pt(A0, 0, Y0), Pt(A0, 0, Y1), Pt(A1, 0, Y1), Pt(A1, 0, Y0), Col);
			Quad(Section, Pt(A0, Th, Y0), Pt(A1, Th, Y0), Pt(A1, Th, Y1), Pt(A0, Th, Y1), Col);
		}
	}
}

void FDBDMeshBuilder::Statue(const FVector& Base, float YawDeg, float Height, FColor Col, uint32 Seed, bool bHeadless, int32 Pose, int32 Section)
{
	if (!Visible(Base, Height))
	{
		return;
	}
	FDBDRng R(Seed * 3266489917U + 29U);
	const FQuat Q(FVector::UpVector, FMath::DegreesToRadians(YawDeg));
	auto P = [&](float X, float Y, float Z) { return Base + Q.RotateVector(FVector(X, Y, Z)); };
	const float H = Height;
	// plinth
	Box(Section, P(0, 0, H * 0.06f), FVector(H * 0.16f, H * 0.16f, H * 0.06f), Q, Col, 0.02f, Seed);
	const float Z0 = H * 0.12f;
	// legs
	for (int32 s = -1; s <= 1; s += 2)
	{
		Cylinder(Section, P(s * H * 0.045f, 0, Z0), H * 0.045f, H * 0.035f, H * 0.36f, 7, Col, true, 0.05f, Seed + s + 3);
	}
	// torso
	Cylinder(Section, P(0, 0, Z0 + H * 0.36f), H * 0.10f, H * 0.075f, H * 0.30f, 8, Col, true, 0.04f, Seed + 9);
	// head (or a broken neck)
	if (!bHeadless)
	{
		Ellipsoid(Section, P(0, 0, Z0 + H * 0.76f), FVector(H * 0.055f, H * 0.05f, H * 0.065f), Q, 8, 5, Col, 0.05f, Seed + 4);
	}
	else
	{
		Cylinder(Section, P(0, 0, Z0 + H * 0.66f), H * 0.03f, H * 0.02f, H * 0.05f * R.Range(0.5f, 1.2f), 6, Col, true, 0.3f, Seed + 4);
	}
	// arms
	for (int32 s = -1; s <= 1; s += 2)
	{
		FVector Sh = P(s * H * 0.11f, 0, Z0 + H * 0.60f);
		FVector Hand;
		if (Pose == 0)      Hand = P(s * H * 0.30f, H * 0.16f, Z0 + H * 0.48f);         // open, palms up
		else if (Pose == 1) Hand = P(s * H * 0.30f, H * 0.02f, Z0 + H * 0.92f);         // raised
		else                Hand = P(s * H * 0.12f, H * 0.04f, Z0 + H * 0.28f);         // bowed
		Strut(Section, Sh, Hand, H * 0.03f, H * 0.022f, 6, Col, Seed + s + 40);
	}
	// wings: two swept slabs
	for (int32 s = -1; s <= 1; s += 2)
	{
		const FVector Root = P(s * H * 0.06f, -H * 0.07f, Z0 + H * 0.58f);
		const FVector Tip = P(s * H * 0.46f, -H * 0.22f, Z0 + H * (Pose == 1 ? 1.05f : 0.95f));
		const FVector Low = P(s * H * 0.34f, -H * 0.20f, Z0 + H * 0.30f);
		Tri(Section, Root, Tip, Low, Col);
		Tri(Section, Root, Low, Tip, Col);
	}
}

void FDBDMeshBuilder::Rock(const FVector& Center, float Size, FColor Col, uint32 Seed, int32 Section)
{
	FDBDRng R(Seed * 668265263U + 31U);
	const FVector Radii(Size * R.Range(0.7f, 1.2f), Size * R.Range(0.7f, 1.2f), Size * R.Range(0.45f, 0.9f));
	Ellipsoid(Section, Center + FVector(0, 0, Radii.Z * 0.25f), Radii, FQuat(FVector::UpVector, R.Range(0, 2 * PI)), 8, 5, Col, 0.32f, Seed, true);
}

void FDBDMeshBuilder::DeadTree(const FVector& Base, float Height, float Girth, uint32 Seed, FColor Col, int32 Depth, int32 Section)
{
	if (!Visible(Base, Height * 1.2f))
	{
		return;
	}
	FDBDRng R(Seed * 2246822519U + 37U);
	struct FBranch
	{
		FVector Start;
		FVector Dir;
		float Length;
		float Radius;
		int32 Level;
	};
	TArray<FBranch> Stack;
	Stack.Add({Base - FVector(0, 0, 30), FVector(R.Range(-0.15f, 0.15f), R.Range(-0.15f, 0.15f), 1.0f).GetSafeNormal(), Height, Girth, 0});
	int32 Guard = 0;
	while (Stack.Num() > 0 && Guard++ < 200)
	{
		FBranch B = Stack.Pop();
		const int32 Segs = 5;
		TArray<FVector> Pts;
		TArray<float> Rd;
		FVector P = B.Start;
		FVector D = B.Dir;
		for (int32 i = 0; i <= Segs; ++i)
		{
			Pts.Add(P);
			Rd.Add(FMath::Max(2.0f, B.Radius * (1.0f - static_cast<float>(i) / (Segs + 0.7f))));
			D = (D + FVector(R.Range(-0.28f, 0.28f), R.Range(-0.28f, 0.28f), B.Level == 0 ? R.Range(0.05f, 0.3f) : R.Range(-0.1f, 0.2f))).GetSafeNormal();
			P += D * (B.Length / Segs);
		}
		Tube(Section, Pts, Rd, 6, Col, 0.06f, Seed + Guard, false, true);
		if (B.Level < Depth)
		{
			const int32 Kids = R.Int(2, 3);
			for (int32 k = 0; k < Kids; ++k)
			{
				const int32 At = R.Int(2, Segs);
				FVector ND = (FVector(R.Range(-1, 1), R.Range(-1, 1), R.Range(0.1f, 1.0f)) + D * 0.3f).GetSafeNormal();
				Stack.Add({Pts[At], ND, B.Length * R.Range(0.45f, 0.7f), Rd[At] * 0.75f, B.Level + 1});
			}
		}
	}
}

// ─────────────────────────────────────────────────────────────────────────────
// terrain
// ─────────────────────────────────────────────────────────────────────────────
void FDBDMeshBuilder::TerrainGrid(int32 S, const FVector2D& Min, const FVector2D& Max, int32 Res, TFunctionRef<float(float, float)> Height,
                                  TFunctionRef<FColor(float, float, float, const FVector&)> Colour, float NormalStep)
{
	FDBDSectionData& D = Sections[S];
	const int32 Base = D.Verts.Num();
	const int32 N = Res + 1;
	D.Verts.Reserve(Base + N * N);
	for (int32 j = 0; j < N; ++j)
	{
		const float Y = FMath::Lerp(Min.Y, Max.Y, static_cast<float>(j) / Res);
		for (int32 i = 0; i < N; ++i)
		{
			const float X = FMath::Lerp(Min.X, Max.X, static_cast<float>(i) / Res);
			const float Z = Height(X, Y);
			const float Dx = Height(X - NormalStep, Y) - Height(X + NormalStep, Y);
			const float Dy = Height(X, Y - NormalStep) - Height(X, Y + NormalStep);
			const FVector Nrm = FVector(Dx, Dy, 2.0f * NormalStep).GetSafeNormal();
			D.Verts.Add(FVector(X, Y, Z));
			D.Normals.Add(Nrm);
			D.Colors.Add(Colour(X, Y, Z, Nrm));
			D.UVs.Add(FVector2D(X, Y) * 0.001f);
		}
	}
	for (int32 j = 0; j < Res; ++j)
	{
		for (int32 i = 0; i < Res; ++i)
		{
			const int32 V00 = Base + j * N + i;
			const int32 V10 = V00 + 1;
			const int32 V01 = V00 + N;
			const int32 V11 = V01 + 1;
			AddTriIndices(D, V00, V10, V11);
			AddTriIndices(D, V00, V11, V01);
		}
	}
}
