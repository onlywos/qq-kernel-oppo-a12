# QQ Kernel — Oppo A12

Custom kernel 4.9.117 for the Oppo A12 (MT6765, vendor A71), running GSI LineageOS 19.1 (Android 12L).
Base: KAGA-KOKO/Kernel_CPH2083 `stable`, defconfig `oppo6765_19451_defconfig`.

Working (phone-confirmed, cam56): front/rear camera + video, Wi-Fi/hotspot/Bluetooth, fingerprint.

Key fixes on top of the base:
- Camera/MDP: MDP graft from ALPS + official Oppo `mdp_ioctl_ex`; removed the extra `extension` field in `mdp_def.h` `cmdqSecDataStruct` (8-byte shift); `LIST_HEAD job_mapping_list`; ioctl `0x80307815` async_wait; `mdp_ion_create` late init.
- Connectivity: Realme connectivity graft in-tree + the QQ Connsys Ready module (separate repo `onlywos/qq-connsys-ready`) raising `vendor.connsys.driver.ready=yes`. Built-in connsys attempts all failed; the module is the proven way.

## Branches

- `full-source` — cam56 full source snapshot. No KernelSU, no tuning (APatch era).
- `ksu` — `full-source` + KernelSU. No tuning.
- `ksu-tuning` — `ksu` + tuning TUNE1–TUNE14. Current stable.

BakaSU / KernelSU-Next experiments are not in any of these branches.

## This branch: ksu

`full-source` + KernelSU v0.9.5 (11872, the last version that compiles on kernel 4.9), integrated with manual hooks.
Includes the fix for ksud not starting from init: `/data` is mounted `nosuid`, so SELinux denied the init→su transition; a narrow exception plus ksud post-fs-data in `nonencrypted` and `reset_avc_cache` fixed it (KSU12/KSU13).
No tuning on this branch — performance changes live on `ksu-tuning`.
