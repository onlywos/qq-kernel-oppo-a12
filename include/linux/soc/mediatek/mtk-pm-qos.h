#ifndef _MTK_PM_QOS_H
#define _MTK_PM_QOS_H
#include <linux/list.h>
#include <linux/plist.h>
#include <linux/types.h>
enum { MTK_PM_QOS_MEMORY_BANDWIDTH = 100, MTK_PM_QOS_DISP_FREQ, MTK_PM_QOS_MDP_FREQ, MTK_PM_QOS_ISP_FREQ };
struct mtk_pm_qos_request { struct list_head list_node; struct plist_node node; unsigned int pm_qos_class; char owner[20]; };
static inline void mtk_pm_qos_add_request(struct mtk_pm_qos_request *r, unsigned int c, s32 v) {}
static inline void mtk_pm_qos_update_request(struct mtk_pm_qos_request *r, s32 v) {}
static inline void mtk_pm_qos_remove_request(struct mtk_pm_qos_request *r) {}
#endif
