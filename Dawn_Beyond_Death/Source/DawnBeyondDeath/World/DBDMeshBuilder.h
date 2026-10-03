#pragma once

#include "CoreMinimal.h"
#include "World/DBDNoise.h"

/** Material slots shared by every region; each region maps them to its own material instances. */
namespace DBDSection
{
	enum Type : int32
	{
		Terrain = 0,   // ground (vertex colours: R rock, G road/paving, B ember/moss/wet)
		Stone,         // worked masonry, columns, arches
		DarkStone,     // burnt / dead stone, rubble
		Wood,          // trunks, roots, beams, bone-white dead trees
		Glow,          // emissive: ember, fungus, glass, lamps (no collision)
		Special,       // statues / canopy foliage (region specific)
		Water,         // still water (no collision)
		Beam,          // additive light shafts (no collision)
		Lamp,          // warm wayfinding lights along the true road, the same gold in every region (no collision)
		Smoke,         // rising smoke, translucent (no collision); vertex colour B = density, G = ember underglow
		Count
	};
}

struct FDBDSectionData
{
	TArray<FVector> Verts;
	TArray<int32> Tris;
	TArray<FVector> Normals;
	TArray<FColor> Colors;
	TArray<FVector2D> UVs;

	int32 NumVerts() const { return Verts.Num(); }
	bool IsEmpty() const { return Verts.Num() == 0; }
};

/**
 * FDBDMeshBuilder
 * Builds the procedural geometry for a chunk (or an always-loaded landmark) as one mesh section per material.
 * Thread-safe (no UObject access). All units are centimetres, world space.
 *
 * Vertex colour convention for the structure materials:
 *   R = tint variation   G = ember-crack / glow amount   B = wetness / moss / soot   A = 255
 */
/**
 * A ruined building (WASTELAND.md §2): a shell of facades with window openings, broken off bay by bay, floors hanging where
 * the walls went, rebar, fires in the windows, rubble at its foot. All sizes in cm, in the building's own frame (X along Width).
 */
struct FDBDRuinSpec
{
	FVector Base = FVector::ZeroVector;   // ground centre of the footprint
	float Yaw = 0.0f;
	float Width = 1600.0f;
	float Depth = 1200.0f;
	int32 Floors = 4;
	float FloorHeight = 380.0f;
	float Damage = 0.5f;                  // 0 whole .. 1 a stump
	float LeanDeg = 0.0f;                 // the whole building tilting on its base...
	float LeanDir = 0.0f;                 // ...toward this local yaw
	float Burning = 0.0f;                 // chance a standing window glows with fire
	float Frozen = 0.0f;                  // 0: what broke off is gone; >0: it hangs in the air, flung out and up (the Cathedral)
	FColor Col = FColor(120, 0, 60, 255);
	uint32 Seed = 1;
	int32 WallSection = DBDSection::DarkStone;
	int32 SlabSection = DBDSection::Stone;
};

class FDBDMeshBuilder
{
public:
	FDBDSectionData Sections[DBDSection::Count];

	/** When set, primitives whose bounding sphere misses the box (XY only) are skipped. */
	FBox2D ClipXY = FBox2D(ForceInit);
	bool bClip = false;

	void SetClip(const FBox2D& Box) { ClipXY = Box; bClip = true; }

	/** True if a sphere at Center with Radius overlaps the clip box (always true when unclipped). */
	bool Visible(const FVector& Center, float Radius) const
	{
		if (!bClip) return true;
		return Center.X + Radius >= ClipXY.Min.X && Center.X - Radius <= ClipXY.Max.X &&
		       Center.Y + Radius >= ClipXY.Min.Y && Center.Y - Radius <= ClipXY.Max.Y;
	}
	bool InClip(const FVector2D& P) const { return !bClip || ClipXY.IsInside(P); }

	// ── raw ─────────────────────────────────────────────────────────────────
	/** Quad given counter-clockwise as seen from outside. Flat shaded. */
	void Quad(int32 S, const FVector& A, const FVector& B, const FVector& C, const FVector& D, FColor Col);
	void Tri(int32 S, const FVector& A, const FVector& B, const FVector& C, FColor Col);
	/** Generic hexahedron: bottom face 0-3 (ccw from above), top face 4-7. */
	void Hex(int32 S, const FVector V[8], FColor Col);

	// ── solids ──────────────────────────────────────────────────────────────
	/** Box with centre / half extents / rotation, optional per-corner jitter (ruined, chipped look). */
	void Box(int32 S, const FVector& Center, const FVector& Half, const FQuat& Rot, FColor Col, float Jitter = 0.0f, uint32 Seed = 0);
	void BoxYaw(int32 S, const FVector& Center, const FVector& Half, float YawDeg, FColor Col, float Jitter = 0.0f, uint32 Seed = 0)
	{
		Box(S, Center, Half, FQuat(FVector::UpVector, FMath::DegreesToRadians(YawDeg)), Col, Jitter, Seed);
	}
	/** Vertical prism / cone frustum from Base upward. */
	void Cylinder(int32 S, const FVector& Base, float RadiusBottom, float RadiusTop, float Height, int32 Sides, FColor Col,
	              bool bCapTop = true, float Jitter = 0.0f, uint32 Seed = 0);
	/** Ellipsoid blob (rocks, canopy masses, boulders). Rot orients the radii. */
	void Ellipsoid(int32 S, const FVector& Center, const FVector& Radii, const FQuat& Rot, int32 Segments, int32 Rings, FColor Col,
	               float Noise = 0.0f, uint32 Seed = 0, bool bFlatBottom = false);
	/** Loft a ring along a polyline (roots, trunks, pipes, ribs). Radii per point. */
	void Tube(int32 S, const TArray<FVector>& Pts, const TArray<float>& Radii, int32 Sides, FColor Col, float Jitter = 0.0f, uint32 Seed = 0,
	          bool bCapStart = false, bool bCapEnd = true);
	/** A tapering tube between two points. */
	void Strut(int32 S, const FVector& A, const FVector& B, float RadiusA, float RadiusB, int32 Sides, FColor Col, uint32 Seed = 0);

	// ── architecture ────────────────────────────────────────────────────────
	/**
	 * Fluted column with plinth and optional capital. `Broken` 0..1 = how much of the shaft is missing
	 * (jagged top); `Lean` tilts the shaft (degrees).
	 */
	void Column(const FVector& Base, float Height, float Radius, FColor Col, uint32 Seed, float Broken = 0.0f, bool bCapital = true,
	            bool bPlinth = true, float LeanDeg = 0.0f, int32 Sides = 14, int32 Section = DBDSection::Stone);
	/**
	 * Arch across an opening: two piers and a ring of voussoirs. Facing is the arch's axis (the direction you walk through it).
	 * Span = clear opening, Rise = height of the crown above the springing line, Pointed = gothic point.
	 * Missing = fraction of stones knocked out; Drop = how far surviving stones slump.
	 */
	void Arch(const FVector& Base, float YawDeg, float Span, float Rise, float PierHeight, float PierWidth, float Depth, float Thickness,
	          FColor Col, uint32 Seed, float Missing = 0.0f, float Drop = 0.0f, bool bPointed = false, int32 Blocks = 15,
	          int32 Section = DBDSection::Stone);
	/** Straight wall from A to B (ground positions), with optional ragged top. */
	void Wall(const FVector& A, const FVector& B, float Height, float Thickness, FColor Col, uint32 Seed, float Ragged = 0.0f,
	          int32 Section = DBDSection::Stone);
	/** Stairs climbing along +X of the local frame (Yaw), Steps of Rise x Run. */
	void Stairs(const FVector& Base, float YawDeg, int32 Steps, float Width, float Rise, float Run, FColor Col, int32 Section = DBDSection::Stone);
	/** Vaulted ceiling / barrel roof over [A,B] with given span (tunnels, undercroft, nave aisles). */
	void Vault(const FVector& Base, float YawDeg, float Length, float Span, float Rise, float Thickness, FColor Col, uint32 Seed, int32 Ribs = 10,
	           int32 Section = DBDSection::Stone);
	/** A humanoid statue silhouette (plinth + body + wings), headless if bHeadless. Scale in cm height. */
	void Statue(const FVector& Base, float YawDeg, float Height, FColor Col, uint32 Seed, bool bHeadless, int32 Pose = 0, int32 Section = DBDSection::Special);
	/** Scattered rock. */
	void Rock(const FVector& Center, float Size, FColor Col, uint32 Seed, int32 Section = DBDSection::DarkStone);
	/** See FDBDRuinSpec. Implemented in DBDMeshBuilder_Ruins.cpp. */
	void RuinedBuilding(const FDBDRuinSpec& Spec);
	/** Pancaked floors and piled blocks where a building came all the way down. */
	void RubbleHeap(const FVector& Base, float Radius, float Height, FColor Col, uint32 Seed, int32 Section = DBDSection::DarkStone);
	/** A column of smoke rising from Base and leaning with the wind (DBDSection::Smoke). */
	void SmokeColumn(const FVector& Base, float Height, float Radius, uint32 Seed);
	/** A gnarled, branching dead tree. */
	void DeadTree(const FVector& Base, float Height, float Girth, uint32 Seed, FColor Col, int32 Depth = 3, int32 Section = DBDSection::Wood);

	// ── terrain ─────────────────────────────────────────────────────────────
	/** Regular grid over Min..Max with Res cells per side. Height and colour callbacks are evaluated at each vertex. */
	void TerrainGrid(int32 S, const FVector2D& Min, const FVector2D& Max, int32 Res, TFunctionRef<float(float, float)> Height,
	                 TFunctionRef<FColor(float, float, float, const FVector&)> Colour, float NormalStep = 200.0f);

	// ── misc ────────────────────────────────────────────────────────────────
	int32 TotalVerts() const
	{
		int32 N = 0;
		for (const FDBDSectionData& D : Sections) N += D.NumVerts();
		return N;
	}

private:
	void AddTriIndices(FDBDSectionData& D, int32 A, int32 B, int32 C);
};

FORCEINLINE FColor DBDColor(uint8 Tint, uint8 Glow = 0, uint8 Wet = 0) { return FColor(Tint, Glow, Wet, 255); }
