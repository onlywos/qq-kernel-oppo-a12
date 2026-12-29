# QQ Kernel — Oppo A12

Custom kernel 4.9.117 for the Oppo A12 (MT6765, vendor A71), running GSI LineageOS 19.1 (Android 12L).
Base: KAGA-KOKO/Kernel_CPH2083 `stable`, defconfig `oppo6765_19451_defconfig`.

Working (phone-confirmed, cam56): front/rear camera + video, Wi-Fi/hotspot/Bluetooth, fingerprint.

Key fixes on top of the base:
- Camera/MDP: MDP graft from ALPS + official Oppo `mdp_ioctl_ex`; removed the extra `extension` field in `mdp_def.h` `cmdqSecDataStruct` (8-byte shift); `LIST_HEAD job_mapping_list`; ioctl `0x80307815` async_wait; `mdp_ion_create` late init.
- Connectivity: Realme connectivity graft in-tree + the QQ Connsys Ready module (separate repo `onlywos/qq-connsys-ready`) raising `vendor.connsys.driver.ready=yes`. Built-in connsys attempts all failed; the module is the proven way.

## Branches

- `full-source` — cam56 full source snapshot. No KernelSU, no tuning.
- `ksu` — `full-source` + KernelSU. No tuning.
- `ksu-tuning` — `ksu` + tuning TUNE1–TUNE15. Current stable.

BakaSU / KernelSU-Next experiments are not in any of these branches.

## This branch: ksu-tuning

`ksu` + tuning TUNE1–TUNE15, applied and phone-tested one at a time. Current stable build: TUNE15 (connsys ready flag planted in KernelSU, Wi-Fi auto-starts without a module).

- CPU: big cluster 2.383 GHz, small cluster 1.901 GHz, CCI 1.101 GHz
- GPU: 730/580/400 MHz
- Network: TCP BBR + fq_codel
- Memory/IO: KSM, BFQ I/O scheduler (backported to 4.9)
- Double-tap-to-wake: touchpanel driver sends `KEY_POWER` on double tap (GSI ignores the stock `KEY_F4`); switch at `/proc/touchpanel/double_tap_enable`
- Input boost (`CONFIG_MTK_PERFMGR_TOUCH_BOOST`), CIFS/NFS filesystems

Companion modules:
- QQ Tuning (v1.9) lives in its own repo `onlywos/qq-tuning` — zram 1.5 GB zstd, swappiness/LMK, CPU freq floors, BFQ + read-ahead, dirty writeback 5/10, schedtune boost, charging current limit, KSM on, fq_codel default qdisc
- `modules/qq_dt2w` v1.0 — enables double-tap-to-wake at boot

Note: TUNE7 (kernel debug off) bootlooped and was reverted; it is not part of this branch.
