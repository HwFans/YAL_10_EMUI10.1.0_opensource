/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2017-2019. All rights reserved.
 * Description: this file provide initialization of the ivp dev
 * Author: chenweiyu
 * Create: 2017-02-18
 */

#ifndef _IVP_PLATFORM_H_
#define _IVP_PLATFORM_H_

#include <linux/fs.h>
#include <linux/atomic.h>
#include <linux/device.h>
#include <linux/miscdevice.h>
#include <linux/platform_device.h>
#include <linux/pm_wakeup.h>
#include <linux/regulator/consumer.h>
#include <linux/version.h>
#include "ivp.h"

/* addr defines for block IVP_CFG_NON_SEC_REG(fama) */
#define ADDR_IVP_CFG_SEC_REG_IVP_FAMA_CTRL0        0x0530
#define ADDR_IVP_CFG_SEC_REG_FAMA_ADDR_REMAP0_0    0x0534
#define ADDR_IVP_CFG_SEC_REG_FAMA_ADDR_REMAP0_1    0x0538
#define ADDR_IVP_CFG_SEC_REG_FAMA_ADDR_REMAP0_2    0x053C

#define IVP_CLK_LEVEL_LOW               1
#define IVP_CLK_LEVEL_MEDIUM            2
#define IVP_CLK_LEVEL_HIGH              3

#define LISTENTRY_SIZE                  0x00600000
#define GIC_IRQ_CLEAR_REG               0xE82B11A4

#define IVP_CLKRATE_HIGH                640000000
#define IVP_CLKRATE_MEDIUM              480000000
#define IVP_CLKRATE_LOW                 415000000

#define IVP_SEC_BUFF_SIZE               0x200000
#define IVP_SEC_SHARE_ADDR              0x11600000
#define IVP_SEC_LOG_ADDR                0x11680000

#define IVP_REG_OFF_MEM_CTRL3           0x0290
#define IVP_REG_OFF_MEM_CTRL4           0x0294
#define IVP_REG_OFF_MST_MID_CFG         0x0338
#define IVP_MEM_CTRL3_VAL               0x02600260
#define IVP_MEM_CTRL4_VAL               0x00000260
#define IVP__MST_MID_CFG_VAL            0x00006A69

#define IVP_APB_GATE_CLOCK_VAL          0x00003FFF
#define IVP_TIMER_WDG_RST_DIS_VAL       0x0000007F

#define RST_IVP32_PROCESSOR_EN          0x02
#define RST_IVP32_DEBUG_EN              0x01
#define RST_IVP32_JTAG_EN               0x04

struct ivp_iomem_res {
	char __iomem *cfg_base_addr;
	char __iomem *pctrl_base_addr;
	char __iomem *pericrg_base_addr;
	char __iomem *gic_base_addr;
};

struct ivp_sec_device {
	struct task_struct *secivp_kthread;
	wait_queue_head_t secivp_wait;
	bool secivp_wake;
	atomic_t ivp_image_success;
	struct completion load_completion;
	unsigned long ivp_sec_phymem_addr;
};

struct ivp_device {
	struct ivp_iomem_res io_res;
	struct clk *clk;
	unsigned int clk_rate;
	unsigned int middle_clk_rate;
	unsigned int low_clk_rate;
	unsigned int clk_level;
	unsigned int clk_usrsetrate;
	unsigned int lowfrq_pd_clk_rate;
	unsigned int lowtemp_clk_rate;
	unsigned int wdg_irq;
	atomic_t wdg_sleep;
	unsigned int dwaxi_dlock_irq;
	struct semaphore wdg_sem;
	int sect_count;
	struct ivp_sect_info *sects;
	struct ivp_sect_info *sec_sects;
	struct dentry *debugfs;
	struct miscdevice device;
	struct regulator *regulator;
	struct regulator *ivp_media1_regulator;
	unsigned long smmu_pgd_base;
	struct ivp_smmu_dev *smmu_dev;
	atomic_t accessible;
	atomic_t poweron_access;
	atomic_t poweron_success;
	void *vaddr_memory;
	struct wakeup_source ivp_power_wakelock;
	struct mutex ivp_wake_lock_mutex;
	struct mutex ivp_load_image_mutex;
	struct mutex ivp_power_up_off_mutex;
	struct mutex ivp_open_release_mutex;
	int ivp_meminddr_len;
	unsigned int dynamic_mem_size;
	unsigned int dynamic_mem_section_size;
	unsigned int ivp_sec_support;
	unsigned int ivp_secmode;
	int ivp_sec_buff_fd;
	struct ivp_sec_device *sec_dev;
	struct platform_device *ivp_pdev;
};

int ivp_poweron_pri(struct ivp_device *ivp_devp);
int ivp_poweron_remap(struct ivp_device *ivp_devp);
int ivp_poweroff_pri(struct ivp_device *ivp_devp);
int ivp_init_pri(struct platform_device *plat_dev, struct ivp_device *ivp_devp);
void ivp_deinit_pri(struct ivp_device *ivp_devp);
int ivp_change_clk(struct ivp_device *ivp_devp, unsigned int level);
int ivp_init_resethandler(struct ivp_device *ivp_devp);
void ivp_deinit_resethandler(struct ivp_device *ivp_devp);
int ivp_check_resethandler(struct ivp_device *ivp_devp);
int ivp_sec_loadimage(struct ivp_device *ivp_devp __attribute__((unused)));
void ivp_dev_hwa_enable(struct ivp_device *ivp_devp);
void ivp_hw_enable_reset(struct ivp_device *ivp_devp);

#endif /* _IVP_PLATFORM_H_ */
