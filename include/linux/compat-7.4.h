#ifndef LINUX_7_4_COMPAT_H
#define LINUX_7_4_COMPAT_H

/* Kernel API renames and removals from 6.1 up to 7.4, used by the driver under the old names. */
#include <linux/version.h>

#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6,1,0))
#define prandom_u32 get_random_u32
#endif

#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6,15,0))
#define del_timer timer_delete
#define del_timer_sync timer_delete_sync
#endif

#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6,16,0))
#define from_timer timer_container_of
#endif

/*
 * cfg80211 API changes only apply to the kernel's own cfg80211, not to the
 * bundled backport (CONFIG_CPTCFG_CFG80211), which keeps its own API.
 */
#define ATBM_KCFG_GEQ(a,b,c) ((LINUX_VERSION_CODE >= KERNEL_VERSION(a,b,c)) && !CONFIG_CPTCFG_CFG80211)

/* 6.3 added the mesh control argument */
#if ATBM_KCFG_GEQ(6,3,0)
#define ATBM_AMSDU_MESH_CONTROL , 0
#else
#define ATBM_AMSDU_MESH_CONTROL
#endif

/* 6.17 added the link id */
#if ATBM_KCFG_GEQ(6,17,0)
#define ATBM_SPURIOUS_LINK -1,
#else
#define ATBM_SPURIOUS_LINK
#endif

/* 7.1 reports new and deleted stations on the wireless_dev */
#if ATBM_KCFG_GEQ(7,1,0)
#define atbm_sta_event_dev(ndev) ((ndev)->ieee80211_ptr)
#else
#define atbm_sta_event_dev(ndev) (ndev)
#endif

#endif /* LINUX_7_4_COMPAT_H */
