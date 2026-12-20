// Ashen Rise landmark generators. Included at the end of DBDRegion_AshenRise.cpp (members of FAshenRise).

void FAshenRise::Crater(FDBDMeshBuilder& B) const
{
	FDBDRng R(1, 1, Seed);
	// ring of cracked pavement around the bowl
	for (int32 i = 0; i < 44; ++i)
	{
		const float A = 2 * PI * i / 44.0f + R.Range(-0.03f, 0.03f);
		const float Rad = M(R.Range(41.0f, 55.0f));
		const FVector P = GroundAt(FMath::Cos(A) * Rad, M(-1400) + FMath::Sin(A) * Rad, 12.0f);
		B.BoxYaw(DBDSection::Stone, P, FVector(R.Range(300, 560), R.Range(180, 340), R.Range(14, 40)), FMath::RadiansToDegrees(A) + R.Range(-15, 15),
		         DBDColor(static_cast<uint8>(R.Range(70, 150)), static_cast<uint8>(R.Range(0, 60)), 30), 0.08f, i);
	}
	// shattered altar ring: broken pillars around the first shrine
	for (int32 i = 0; i < 9; ++i)
	{
		const float A = 2 * PI * i / 9.0f;
		const FVector P = GroundAt(M(30) + FMath::Cos(A) * M(11), M(-1385) + FMath::Sin(A) * M(11));
		B.Column(P, R.Range(250, 900), R.Range(45, 70), DBDColor(150, 40, 30), 50 + i, R.Range(0.2f, 0.9f), false);
	}
	// scattered slabs on the crater floor
	for (int32 i = 0; i < 26; ++i)
	{
		const float A = R.Range(0, 2 * PI);
		const float Rad = M(R.Range(6.0f, 36.0f));
		const FVector P = GroundAt(FMath::Cos(A) * Rad, M(-1400) + FMath::Sin(A) * Rad, 5.0f);
		B.BoxYaw(DBDSection::DarkStone, P, FVector(R.Range(50, 160), R.Range(40, 120), R.Range(8, 25)), R.Range(0, 360), DBDColor(90, 0, 60), 0.1f, 200 + i);
	}
	// glassed rim: fused crystals
	for (int32 i = 0; i < 30; ++i)
	{
		const float A = R.Range(0, 2 * PI);
		const float Rad = M(R.Range(60.0f, 100.0f));
		const FVector P = GroundAt(FMath::Cos(A) * Rad, M(-1400) + FMath::Sin(A) * Rad);
		B.Cylinder(DBDSection::DarkStone, P, R.Range(40, 90), 4.0f, R.Range(300, 900), 5, DBDColor(200, 40, 80), false, 0.1f, 300 + i);
	}
}

void FAshenRise::EchoAlcove(FDBDMeshBuilder& B) const
{
	const FVector G = GroundAt(M(-700), M(-950), -30.0f);
	B.Arch(G, 0.0f, 520, 300, 520, 200, 500, 170, DBDColor(120, 20, 60), 91, 0.15f, 30.0f, true, 13);
	B.Vault(G + FVector(0, 800, 40), 90.0f, 1700, 900, 420, 140, DBDColor(100, 0, 90), 92, 8);
	B.Box(DBDSection::Stone, G + FVector(0, 1400, 90), FVector(160, 80, 90), FQuat::Identity, DBDColor(170, 60, 40), 0.03f, 93);   // the Echo stone
	for (int32 i = -1; i <= 1; i += 2)
	{
		B.Wall(G + FVector(i * 520, -260, 0), G + FVector(i * 520, 1600, 0), 700, 180, DBDColor(110, 0, 90), 94 + i, 0.5f, DBDSection::DarkStone);
	}
}

void FAshenRise::Watchtower(FDBDMeshBuilder& B) const
{
	FDBDRng R(650, 900, Seed);
	const FVector G = GroundAt(M(650), M(-900), -100.0f);
	float Z = 0.0f;
	for (int32 i = 0; i < 9; ++i)
	{
		const float W = M(5.5f) - i * 22.0f;
		const FVector Lean = FVector(i * i * 14.0f, i * i * 5.0f, 0);
		B.BoxYaw(DBDSection::Stone, G + Lean + FVector(0, 0, Z + 220), FVector(W, W, 220), i * 2.0f, DBDColor(static_cast<uint8>(R.Range(90, 170)), 0, 60), 0.02f, i);
		B.BoxYaw(DBDSection::DarkStone, G + Lean + FVector(W - 4, 0, Z + 230), FVector(30, 50, 90), i * 2.0f, DBDColor(30, 0, 100), 0.0f, 20 + i);
		Z += 440.0f;
	}
	// outside stair spiralling up
	for (int32 s = 0; s < 44; ++s)
	{
		const float A = s * 0.31f;
		const float Rad = M(6.6f);
		B.BoxYaw(DBDSection::Stone, G + FVector(FMath::Cos(A) * Rad, FMath::Sin(A) * Rad, 80 + s * 84), FVector(180, 110, 24), FMath::RadiansToDegrees(A) + 90,
		         DBDColor(120, 0, 50), 0.04f, 60 + s);
	}
	// broken crown
	for (int32 i = 0; i < 6; ++i)
	{
		const float A = i * 1.05f;
		B.Cylinder(DBDSection::Stone, G + FVector(FMath::Cos(A) * 300 + 1200, FMath::Sin(A) * 300 + 420, Z), 90, 30, R.Range(200, 600), 5, DBDColor(120, 0, 60), false, 0.2f, 90 + i);
	}
}

void FAshenRise::Colonnade(FDBDMeshBuilder& B) const
{
	const float Base = Slope(-550.0f) + 0.5f;
	int32 Idx = 0;
	for (int32 xi = -5; xi <= 5; ++xi)
	{
		for (int32 yi = -4; yi <= 4; ++yi)
		{
			FDBDRng R(xi, yi, Seed + 9);
			++Idx;
			if (R.Chance(0.35f)) continue;
			const float Xm = xi * 21.0f + R.Range(-1.5f, 1.5f);
			const float Ym = -550.0f + yi * 21.0f + R.Range(-1.5f, 1.5f);
			const FVector G = FVector(M(Xm), M(Ym), M(Base));
			if (!B.Visible(G, 4000)) continue;
			const float Roll = R.Float();
			if (Roll < 0.45f)
			{
				B.Column(G, R.Range(900, 2600), R.Range(110, 160), DBDColor(static_cast<uint8>(R.Range(80, 170)), 0, 70), 500 + Idx, R.Range(0.0f, 0.55f), true, true, R.Range(-3.0f, 3.0f));
			}
			else if (Roll < 0.7f)
			{
				B.Column(G, R.Range(400, 900), R.Range(110, 160), DBDColor(100, 0, 70), 500 + Idx, R.Range(0.5f, 1.0f), false);
			}
			else
			{
				// a toppled column lying in the court
				const float Len = R.Range(1100, 2000);
				const float Yaw = R.Range(0, 2 * PI);
				const FVector A = G + FVector(0, 0, 120);
				const FVector Bp = A + FVector(FMath::Cos(Yaw), FMath::Sin(Yaw), 0) * Len;
				B.Strut(DBDSection::Stone, A, Bp, 140, 118, 12, DBDColor(110, 0, 90), 600 + Idx);
				B.Column(G, 180, 150, DBDColor(110, 0, 90), 700 + Idx, 0.0f, false);      // its stump
			}
		}
	}
	// the north wall with the sealed passage, where the Processional Way meets it (the stones in it are an
	// ADBDSealedPassage - FDBDRegionDef::Seals - so they can open)
	const float ArchX = RoadX(SealY);
	const FVector Wn = FVector(M(ArchX), M(SealY), M(Base));
	B.Wall(FVector(M(-120), M(SealY), M(Base)), Wn + FVector(M(-9), 0, 0), 2200, 400, DBDColor(110, 20, 70), 801, 0.25f);
	B.Wall(Wn + FVector(M(9), 0, 0), FVector(M(120), M(SealY), M(Base)), 2200, 400, DBDColor(110, 20, 70), 802, 0.25f);
	B.Arch(Wn, 0.0f, 1500, 700, 900, 300, 400, 220, DBDColor(120, 20, 70), 803, 0.0f, 0.0f, true, 17);
	// side walls
	B.Wall(FVector(M(-120), M(-640), M(Base)), FVector(M(-120), M(-458), M(Base)), 1400, 380, DBDColor(100, 0, 90), 805, 0.7f, DBDSection::DarkStone);
	B.Wall(FVector(M(120), M(-640), M(Base)), FVector(M(120), M(-458), M(Base)), 1400, 380, DBDColor(100, 0, 90), 806, 0.7f, DBDSection::DarkStone);
}

void FAshenRise::Aqueduct(FDBDMeshBuilder& B) const
{
	int32 Idx = 0;
	for (float Xm = -960.0f; Xm <= 560.0f; Xm += 24.0f)
	{
		++Idx;
		FDBDRng R(Idx, 3, Seed);
		const float Yc = -300.0f + 30.0f * FMath::Sin(Xm / 210.0f);
		const FVector G = GroundAt(M(Xm), M(Yc), -30.0f);
		if (!B.Visible(G, 3200)) continue;
		if (R.Chance(0.05f)) continue;                                       // a fallen pier
		const bool bCollapsed = (Idx % 13 == 6) || (Idx % 17 == 3);          // collapsed spans: a way down
		const float PierH = 2300.0f;
		B.Arch(G, 90.0f, 1200, 560, PierH, 260, 800, 190, DBDColor(static_cast<uint8>(R.Range(90, 160)), 0, 70), 900 + Idx, bCollapsed ? 0.65f : 0.05f,
		       bCollapsed ? 90.0f : 12.0f, false, 15);
		if (!bCollapsed)
		{
			// the deck: walkable, exposed
			B.BoxYaw(DBDSection::Stone, G + FVector(0, 0, PierH + 560 + 190 + 40), FVector(1400, 420, 40), 90.0f, DBDColor(110, 0, 60), 0.02f, 950 + Idx);
			for (int32 s = -1; s <= 1; s += 2)
			{
				if (R.Chance(0.5f)) continue;
				B.BoxYaw(DBDSection::Stone, G + FVector(s * 380, R.Range(-500, 500), PierH + 560 + 190 + 130), FVector(50, R.Range(200, 500), 90), 90.0f, DBDColor(100, 0, 80), 0.06f, 990 + Idx * 2 + s);
			}
		}
	}
}

void FAshenRise::Colossus(FDBDMeshBuilder& B) const
{
	const float Theta = FMath::DegreesToRadians(35.0f);
	const FVector D = FVector(FMath::Cos(Theta), FMath::Sin(Theta), 0);
	const FVector Rgt = FVector(-D.Y, D.X, 0);                       // the colossus's left (he lies on his right side)
	const FVector C = GroundAt(M(700), M(-100));
	const FQuat Q(FVector::UpVector, Theta);
	FDBDRng R(700, 100, Seed);
	auto At = [&](float Along, float Side, float Up) { return C + D * M(Along) + Rgt * M(Side) + FVector(0, 0, M(Up)); };
	const FColor Skin = DBDColor(120, 255, 40);

	// spine and ribcage (the ribs are hollow: light falls through them)
	{
		TArray<FVector> Spine;
		TArray<float> Rd;
		for (int32 i = 0; i <= 12; ++i)
		{
			const float A = -60.0f + 130.0f * i / 12.0f;
			Spine.Add(At(A, 8.0f * FMath::Sin(i * 0.5f), 34.0f + 3.0f * FMath::Sin(i * 0.6f)));
			Rd.Add(M(7.0f));
		}
		B.Tube(DBDSection::DarkStone, Spine, Rd, 10, Skin, 0.08f, 11, true, true);
	}
	for (int32 i = 0; i < 12; ++i)
	{
		const float A = -20.0f + 60.0f * i / 11.0f;
		const float Span = 32.0f - FMath::Abs(i - 5.0f) * 1.8f;
		for (int32 side = -1; side <= 1; side += 2)
		{
			TArray<FVector> Pts;
			TArray<float> Rd;
			for (int32 k = 0; k <= 9; ++k)
			{
				const float T = k / 9.0f;
				const float Ang = T * PI * 0.92f;
				Pts.Add(At(A + 4.0f * T, side * Span * FMath::Sin(Ang), 34.0f - Span * 0.8f * (1 - FMath::Cos(Ang)) * 0.9f + 14.0f));
				Rd.Add(M(2.8f - 1.2f * T));
			}
			B.Tube(DBDSection::DarkStone, Pts, Rd, 7, Skin, 0.1f, 20 + i * 2 + side, false, true);
		}
	}
	// shoulders / pelvis masses
	B.Ellipsoid(DBDSection::DarkStone, At(-62, 0, 28), FVector(M(22), M(28), M(24)), Q, 14, 9, Skin, 0.12f, 31, true);
	B.Ellipsoid(DBDSection::DarkStone, At(60, -4, 26), FVector(M(20), M(30), M(22)), Q, 14, 9, Skin, 0.12f, 32, true);
	// legs
	for (int32 side = -1; side <= 1; side += 2)
	{
		TArray<FVector> Pts;
		TArray<float> Rd;
		for (int32 i = 0; i <= 9; ++i)
		{
			const float T = i / 9.0f;
			Pts.Add(At(-70.0f - 90.0f * T, side * (12.0f + 8.0f * T) + 6.0f * FMath::Sin(T * 3.0f), 20.0f - 8.0f * T));
			Rd.Add(M(11.0f - 5.5f * T));
		}
		B.Tube(DBDSection::DarkStone, Pts, Rd, 10, Skin, 0.1f, 40 + side, true, true);
		B.Ellipsoid(DBDSection::DarkStone, At(-165, side * 20.0f, 9.0f), FVector(M(14), M(6), M(5)), Q, 9, 6, Skin, 0.1f, 45 + side, true);
	}
	// the reaching arm and the hand you can climb
	{
		TArray<FVector> Pts;
		TArray<float> Rd;
		for (int32 i = 0; i <= 10; ++i)
		{
			const float T = i / 10.0f;
			Pts.Add(At(50.0f + 20.0f * T, 24.0f + 90.0f * T, 30.0f - 26.0f * T));
			Rd.Add(M(8.0f - 3.0f * T));
		}
		B.Tube(DBDSection::DarkStone, Pts, Rd, 10, Skin, 0.1f, 50, true, true);
		const FVector Palm = At(70, 118, 5.0f);
		B.Ellipsoid(DBDSection::DarkStone, Palm, FVector(M(13), M(15), M(4)), Q, 12, 6, Skin, 0.1f, 51, true);
		for (int32 f = 0; f < 5; ++f)
		{
			const float Fa = -0.6f + f * 0.32f;
			B.Strut(DBDSection::DarkStone, Palm + Rgt * M(6) * Fa * 2 + D * M(-8 + f * 3), Palm + Rgt * M(30) + D * M(-20 + f * 12) + FVector(0, 0, M(2)),
			        M(3.2f - (f == 0 ? 0.6f : 0)), M(2.0f), 7, Skin, 52 + f);
		}
	}
	// the head, face to the sky
	B.Ellipsoid(DBDSection::DarkStone, At(92, -6, 30), FVector(M(24), M(19), M(21)), Q, 14, 10, Skin, 0.08f, 60, false);
	// a great wing standing up from the shoulder blades (shrine S4 sits on it)
	for (int32 i = 0; i < 9; ++i)
	{
		const float T = i / 8.0f;
		const FVector Root = At(46.0f - 8.0f * T, -6.0f - 10.0f * T, 46.0f);
		const FVector Tip = Root + Rgt * M(-38.0f - 30.0f * T) + D * M(-30.0f + 40.0f * T) + FVector(0, 0, M(70.0f - 30.0f * T + 12.0f * FMath::Sin(T * 3.0f)));
		B.Strut(DBDSection::DarkStone, Root, Tip, M(3.4f), M(1.0f), 5, Skin, 70 + i);
		if (i > 0)
		{
			const float T0 = (i - 1) / 8.0f;
			const FVector R0 = At(46.0f - 8.0f * T0, -6.0f - 10.0f * T0, 46.0f);
			const FVector T0p = R0 + Rgt * M(-38.0f - 30.0f * T0) + D * M(-30.0f + 40.0f * T0) + FVector(0, 0, M(70.0f - 30.0f * T0 + 12.0f * FMath::Sin(T0 * 3.0f)));
			B.Quad(DBDSection::DarkStone, R0, T0p, Tip, Root, DBDColor(100, 160, 30));
			B.Quad(DBDSection::DarkStone, R0, Root, Tip, T0p, DBDColor(100, 160, 30));
		}
	}
	// drifts of scorched feathers and rubble around the body
	for (int32 i = 0; i < 40; ++i)
	{
		const float Ax = R.Range(-120, 140), Sd = R.Range(-90, 120);
		const FVector P = At(Ax, Sd, 0);
		B.Rock(FVector(P.X, P.Y, Height(P.X, P.Y)), R.Range(120, 500), Stone(R, 60), 80 + i);
	}
}

void FAshenRise::EmberQuarter(FDBDMeshBuilder& B) const
{
	const float Cx = EmberX(), Cy = EmberY;
	const float Base = Slope(Cy) - 1.0f;
	int32 Idx = 0;
	for (int32 gx = -5; gx <= 5; ++gx)
	{
		for (int32 gy = -5; gy <= 5; ++gy)
		{
			++Idx;
			FDBDRng R(gx, gy, Seed + 33);
			const float Xm = Cx + gx * 42.0f + R.Range(-4, 4);
			const float Ym = Cy + gy * 42.0f + R.Range(-4, 4);
			const float Dist = FMath::Sqrt(FMath::Square(Xm - Cx) + FMath::Square(Ym - Cy));
			if (Dist < 44.0f || Dist > 230.0f) continue;           // the plaza in the middle is open
			if (FMath::Abs(Xm - RoadX(Ym)) < 28.0f) continue;     // the Processional Way is its main street
			if (R.Chance(0.22f)) continue;
			const FVector G = FVector(M(Xm), M(Ym), M(Slope(Ym) - 1.0f));   // the floor climbs with the road (HeightM, H)
			if (!B.Visible(G, 2600)) continue;
			const float W = M(R.Range(13.0f, 20.0f)) * 0.5f, Dp = M(R.Range(12.0f, 19.0f)) * 0.5f;
			const int32 Storeys = R.Int(1, 3);
			const float H = M(4.2f) * Storeys;
			const float Yaw = R.Range(-6.0f, 6.0f);
			const FColor Col = DBDColor(static_cast<uint8>(R.Range(70, 150)), static_cast<uint8>(R.Chance(0.3f) ? 90 : 0), 80);
			const int32 S0 = Idx * 41;
			const FQuat Q(FVector::UpVector, FMath::DegreesToRadians(Yaw));
			auto Wl = [&](FVector A, FVector Bp, float Height, uint32 S)
			{
				B.Wall(G + Q.RotateVector(A), G + Q.RotateVector(Bp), Height, 60.0f, Col, S, 0.55f, DBDSection::DarkStone);
			};
			const float Door = 130.0f;
			Wl(FVector(-W, -Dp, 0), FVector(-Door, -Dp, 0), H * R.Range(0.6f, 1.0f), S0);
			Wl(FVector(Door, -Dp, 0), FVector(W, -Dp, 0), H * R.Range(0.6f, 1.0f), S0 + 1);
			Wl(FVector(W, -Dp, 0), FVector(W, Dp, 0), H * R.Range(0.5f, 1.0f), S0 + 2);
			Wl(FVector(W, Dp, 0), FVector(-W, Dp, 0), H * R.Range(0.5f, 1.0f), S0 + 3);
			Wl(FVector(-W, Dp, 0), FVector(-W, -Dp, 0), H * R.Range(0.5f, 1.0f), S0 + 4);
			if (Storeys > 1)
			{
				B.Box(DBDSection::Stone, G + Q.RotateVector(FVector(W * 0.3f, 0, M(4.2f))), FVector(W * 0.72f, Dp * 0.92f, 26.0f), Q, Col, 0.01f, S0 + 5);
			}
			if (R.Chance(0.35f))     // a burning lamp-light in a doorway
			{
				B.Ellipsoid(DBDSection::Glow, G + Q.RotateVector(FVector(0, -Dp + 80, 180)), FVector(20, 20, 30), Q, 6, 4, DBDColor(255, 255, 0), 0.0f, S0);
			}
		}
	}
	// the plaza: dry fountain basin, broken column, paving ring
	const FVector P = FVector(M(Cx), M(Cy), M(Base));
	B.Cylinder(DBDSection::Stone, P, 900, 860, 90, 20, DBDColor(140, 0, 60), false);
	B.Cylinder(DBDSection::Stone, P + FVector(0, 0, 90), 520, 500, 40, 18, DBDColor(120, 0, 70), true);
	B.Column(P, 1500, 90, DBDColor(150, 30, 50), 123, 0.6f, false);
}

void FAshenRise::CinderObelisks(FDBDMeshBuilder& B) const
{
	for (int32 gx = -8; gx <= 8; ++gx)
	{
		for (int32 gy = -6; gy <= 6; ++gy)
		{
			FDBDRng R(gx, gy, Seed + 44);
			if (!R.Chance(0.3f)) continue;
			const float Xm = 850.0f + gx * 60.0f + R.Range(-20.0f, 20.0f);
			const float Ym = 600.0f + gy * 50.0f + R.Range(-18.0f, 18.0f);
			const float Q = FMath::Sqrt(FMath::Square((Xm - 850.0f) / 520.0f) + FMath::Square((Ym - 600.0f) / 330.0f));
			if (Q > 1.0f) continue;
			const FVector G = GroundAt(M(Xm), M(Ym), -60.0f);
			if (!B.Visible(G, 2500)) continue;
			B.Cylinder(DBDSection::DarkStone, G, R.Range(120, 230), R.Range(20, 60), R.Range(900, 2400), 4,
			           DBDColor(static_cast<uint8>(R.Range(60, 120)), static_cast<uint8>(R.Range(40, 200)), 40), false, 0.05f, gx * 31 + gy);
		}
	}
	// standing stones on Soren's Ridge
	for (int32 i = 0; i < 9; ++i)
	{
		FDBDRng R(i, 5, Seed + 45);
		const float A = i * 0.7f;
		const FVector G = GroundAt(M(1180) + FMath::Cos(A) * M(20), M(800) + FMath::Sin(A) * M(38), -50.0f);
		B.Cylinder(DBDSection::DarkStone, G, R.Range(140, 240), R.Range(60, 100), R.Range(1400, 2600), 5, DBDColor(100, 90, 40), false, 0.08f, 200 + i);
	}
}

void FAshenRise::HollowGrove(FDBDMeshBuilder& B) const
{
	// the Empty Choir: rows of benches facing north with empty armour seated in them
	const float Cx = -400.0f, Cy = 900.0f;
	int32 Idx = 0;
	for (int32 row = 0; row < 7; ++row)
	{
		for (int32 col = -3; col <= 3; ++col)
		{
			++Idx;
			FDBDRng R(row, col, Seed + 55);
			if (R.Chance(0.12f)) continue;
			const float Xm = Cx + col * 7.5f;
			const float Ym = Cy + 60.0f + row * 6.0f;
			const FVector G = GroundAt(M(Xm), M(Ym));
			if (!B.Visible(G, 700)) continue;
			B.BoxYaw(DBDSection::Stone, G + FVector(0, 0, 45), FVector(280, 60, 45), 0.0f, DBDColor(120, 0, 70), 0.03f, Idx);
			if (R.Chance(0.6f))
			{
				// empty armour: a torso shell and helm, nobody inside
				B.Cylinder(DBDSection::Special, G + FVector(0, 0, 90), 44, 36, 100, 8, DBDColor(200, 0, 0), false, 0.06f, Idx * 7);
				B.Ellipsoid(DBDSection::Special, G + FVector(0, 0, 215), FVector(28, 30, 34), FQuat::Identity, 8, 5, DBDColor(210, 0, 0), 0.05f, Idx * 3);
			}
		}
	}
	// the still pool
	B.Cylinder(DBDSection::Stone, GroundAt(M(Cx), M(Cy) - M(28), -20.0f), 1500, 1450, 30, 20, DBDColor(60, 0, 100), true);
}

void FAshenRise::DebrisArch(FDBDMeshBuilder& B) const
{
	const float Ym = DebrisArchY;
	const FVector G = GroundAt(M(RoadX(Ym)), M(Ym), -40.0f);
	B.Arch(G, 0.0f, 5200, 3600, 4300, 900, 1400, 720, DBDColor(110, 50, 70), 7, 0.06f, 70.0f, false, 25, DBDSection::DarkStone);
	FDBDRng R(4, 4, Seed);
	for (int32 i = 0; i < 46; ++i)
	{
		const FVector At(R.Range(-3400, 3400), R.Range(-1200, 1200), R.Range(0, 300));
		const float Size = R.Range(160, 520);
		if (FMath::Abs(At.X) < 700.0f + Size) continue;     // the road's lane: the block that settles (FDBDRegionDef::Seals) fills it
		B.Rock(G + At, Size, Stone(R), 10 + i);
	}
}

void FAshenRise::GateOfAsh(FDBDMeshBuilder& B) const
{
	const float Ym = 1500.0f;
	const FVector G = GroundAt(M(RoadX(Ym)), M(Ym), -40.0f);
	B.Arch(G, 0.0f, 2600, 1400, 3200, 800, 900, 420, DBDColor(100, 30, 70), 17, 0.02f, 20.0f, true, 17);
	for (int32 s = -1; s <= 1; s += 2)
	{
		B.Column(G + FVector(s * 2300, 0, 0), 4600, 240, DBDColor(110, 20, 60), 18 + s, 0.05f, true);
		B.Stairs(G + FVector(s * 1400, -800, 0), 90.0f, 12, 700, 40, 60, DBDColor(100, 0, 70));
	}
}

void FAshenRise::ShrineDressing(FDBDMeshBuilder& B) const
{
	for (const FDBDShrineSpawn& S : Shrines)
	{
		if (!B.Visible(FVector(S.Pos.X, S.Pos.Y, 0), 1600)) continue;
		const FVector G = GroundAt(S.Pos.X, S.Pos.Y, -20.0f);
		FDBDRng R(FMath::RoundToInt(S.Pos.X), FMath::RoundToInt(S.Pos.Y), Seed);
		B.Cylinder(DBDSection::Stone, G, 620, 480, 60, 20, DBDColor(200, 0, 0), true);     // (the sides lean less than 45 degrees: steeper cannot be walked up)
		B.Cylinder(DBDSection::Stone, G + FVector(0, 0, 60), 380, 280, 45, 16, DBDColor(210, 0, 0), true);
		for (int32 i = 0; i < 6; ++i)
		{
			const float A = 2 * PI * i / 6.0f;
			B.Column(G + FVector(FMath::Cos(A) * 520, FMath::Sin(A) * 520, 60), R.Range(360, 520), 34, DBDColor(210, 30, 0), 5 + i, 0.0f, true, true, 0.0f, 8);
		}
	}
}

TSharedRef<FDBDRegionDef> DBDMakeAshenRise()
{
	return MakeShared<FAshenRise>();
}
