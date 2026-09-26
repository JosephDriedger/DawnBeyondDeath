#include "World/DBDRegionDef.h"

TSharedRef<FDBDRegionDef> DBDMakeAshenRise();
TSharedRef<FDBDRegionDef> DBDMakeVeilwood();
TSharedRef<FDBDRegionDef> DBDMakeCathedral();
TSharedRef<FDBDRegionDef> DBDMakeBreakingDawn();

TSharedRef<FDBDRegionDef> DBDCreateRegion(EDBDRegion Region)
{
	switch (Region)
	{
	case EDBDRegion::Veilwood:
		return DBDMakeVeilwood();
	case EDBDRegion::Cathedral:
		return DBDMakeCathedral();
	case EDBDRegion::BreakingDawn:
		return DBDMakeBreakingDawn();
	case EDBDRegion::AshenRise:
	default:
		return DBDMakeAshenRise();
	}
}
