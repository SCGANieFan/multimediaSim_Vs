#include "MediaDefine.h"
#include "MediaManager.h"
//#include "SmfDef.gbl.h"
#include "SmfICS.h"

using namespace smf;
using namespace smf::mmgr;

smf::mmgr::ics_mmgr_t* smf::mmgr::getics() {
	return (ics_mmgr_t*)ics::GetMmgr();
}

smf::mmgr::Locker::Locker(uint32_t timeout)
	:smf::Locker(getics()->lock, timeout)
{

}
