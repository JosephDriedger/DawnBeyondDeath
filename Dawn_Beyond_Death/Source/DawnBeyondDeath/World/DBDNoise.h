#pragma once

#include "CoreMinimal.h"

/**
 * Deterministic, thread-safe noise and random helpers for the procedural regions.
 * Everything here is pure math (no globals) so chunks can be generated on worker threads.
 */
namespace DBDNoise
{
	FORCEINLINE uint32 HashInt(uint32 X)
	{
		X ^= X >> 16;
		X *= 0x7feb352dU;
		X ^= X >> 15;
		X *= 0x846ca68bU;
		X ^= X >> 16;
		return X;
	}

	FORCEINLINE uint32 Hash2(int32 X, int32 Y, int32 Seed)
	{
		return HashInt(static_cast<uint32>(X) * 0x9E3779B1U ^ HashInt(static_cast<uint32>(Y) + 0x85EBCA6BU) ^ HashInt(static_cast<uint32>(Seed) * 0xC2B2AE35U));
	}

	FORCEINLINE float Hash01(int32 X, int32 Y, int32 Seed)
	{
		return (Hash2(X, Y, Seed) >> 8) * (1.0f / 16777216.0f);
	}

	FORCEINLINE float Quintic(float T) { return T * T * T * (T * (T * 6.0f - 15.0f) + 10.0f); }

	/** Smooth value noise in [-1, 1]. */
	FORCEINLINE float Value2D(float X, float Y, int32 Seed)
	{
		const float Fx = FMath::FloorToFloat(X);
		const float Fy = FMath::FloorToFloat(Y);
		const int32 Ix = static_cast<int32>(Fx);
		const int32 Iy = static_cast<int32>(Fy);
		const float Tx = Quintic(X - Fx);
		const float Ty = Quintic(Y - Fy);
		const float A = Hash01(Ix, Iy, Seed);
		const float B = Hash01(Ix + 1, Iy, Seed);
		const float C = Hash01(Ix, Iy + 1, Seed);
		const float D = Hash01(Ix + 1, Iy + 1, Seed);
		return (FMath::Lerp(FMath::Lerp(A, B, Tx), FMath::Lerp(C, D, Tx), Ty)) * 2.0f - 1.0f;
	}

	/** Fractal Brownian motion, roughly [-1, 1]. Frequencies are in cycles per world unit given by the caller. */
	FORCEINLINE float Fbm2D(float X, float Y, int32 Seed, int32 Octaves = 5, float Lacunarity = 2.0f, float Gain = 0.5f)
	{
		float Sum = 0.0f;
		float Amp = 1.0f;
		float Norm = 0.0f;
		for (int32 i = 0; i < Octaves; ++i)
		{
			Sum += Value2D(X, Y, Seed + i * 131) * Amp;
			Norm += Amp;
			X = X * Lacunarity + 17.3f;
			Y = Y * Lacunarity - 9.1f;
			Amp *= Gain;
		}
		return Sum / Norm;
	}

	/** Ridged multifractal in [0, 1]: sharp crests (dunes, escarpments). */
	FORCEINLINE float Ridged2D(float X, float Y, int32 Seed, int32 Octaves = 4)
	{
		float Sum = 0.0f;
		float Amp = 0.5f;
		float Norm = 0.0f;
		for (int32 i = 0; i < Octaves; ++i)
		{
			float N = 1.0f - FMath::Abs(Value2D(X, Y, Seed + i * 71));
			N *= N;
			Sum += N * Amp;
			Norm += Amp;
			X = X * 2.03f + 5.7f;
			Y = Y * 2.03f - 3.1f;
			Amp *= 0.5f;
		}
		return Sum / Norm;
	}

	FORCEINLINE float SmoothStep(float A, float B, float X)
	{
		const float T = FMath::Clamp((X - A) / FMath::Max(B - A, 1e-6f), 0.0f, 1.0f);
		return T * T * (3.0f - 2.0f * T);
	}
}

/** Small deterministic random stream (xorshift32). */
struct FDBDRng
{
	uint32 State;

	explicit FDBDRng(uint32 Seed = 1) : State(Seed ? Seed : 0x9E3779B9U) { Next(); Next(); }
	FDBDRng(int32 A, int32 B, int32 Seed) : State(DBDNoise::Hash2(A, B, Seed) | 1U) { Next(); Next(); }

	FORCEINLINE uint32 Next()
	{
		State ^= State << 13;
		State ^= State >> 17;
		State ^= State << 5;
		return State;
	}
	FORCEINLINE float Float() { return (Next() >> 8) * (1.0f / 16777216.0f); }
	FORCEINLINE float Range(float A, float B) { return A + (B - A) * Float(); }
	FORCEINLINE int32 Int(int32 A, int32 B) { return A + static_cast<int32>(Next() % static_cast<uint32>(B - A + 1)); }
	FORCEINLINE bool Chance(float P) { return Float() < P; }
	FORCEINLINE float Sign() { return (Next() & 1U) ? 1.0f : -1.0f; }
};
