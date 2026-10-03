#pragma once

#include "CoreMinimal.h"

/**
 * Going from one place to another without a hard cut: the view fades to black before a level is opened (which hides the
 * frozen frame while it loads) and fades in from black when the new one starts. Every way the player leaves a level -
 * a region gate, New Game, Continue, Leave - goes through here.
 */
namespace DBDTravel
{
	/** Fade the view to black over Seconds, then open Level. Ignored while a fade-and-open is already under way. */
	DAWNBEYONDDEATH_API void FadeAndOpen(const UObject* WorldContext, FName Level, float Seconds = 0.8f);

	/** Fade in from black over Seconds (arriving). */
	DAWNBEYONDDEATH_API void FadeIn(const UObject* WorldContext, float Seconds = 1.4f);
}
