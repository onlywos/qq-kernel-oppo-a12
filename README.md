> **Warning:** This repository contains personalized fixes and tuning made specifically for my own Oppo A12 and my own setup. It is not a general release. Using it on another device or setup may break things, including boot failures. Use at your own risk; no support or guarantee is provided.

# QQ Kernel — Oppo A12

Custom kernel 4.9.117 for the Oppo A12 (MT6765, vendor A71), running GSI LineageOS 19.1 (Android 12L).
Base: KAGA-KOKO/Kernel_CPH2083 `stable`, defconfig `oppo6765_19451_defconfig`.

Working (phone-confirmed, cam56): front/rear camera + video, Wi-Fi/hotspot/Bluetooth, fingerprint.

Key fixes on top of the base:
- Camera/MDP: MDP graft from ALPS + official Oppo `mdp_ioctl_ex`; removed the extra `extension` field in `mdp_def.h` `cmdqSecDataStruct` (8-byte shift); `LIST_HEAD job_mapping_list`; ioctl `0x80307815` async_wait; `mdp_ion_create` late init.
- Connectivity: Realme connectivity graft in-tree + the QQ Connsys Ready module (separate repo `onlywos/qq-connsys-ready`) raising `vendor.connsys.driver.ready=yes`. Built-in connsys attempts all failed; the module is the proven way.

## Branches

- `full-source` — cam56 full source snapshot. No KernelSU, no tuning.
- `ksu` — `full-source` + KernelSU + connsys ready fix (Wi-Fi starts by itself). No tuning.
- `ksu-tuning` — `ksu` + tuning TUNE1–TUNE15. Current stable.

BakaSU / KernelSU-Next experiments are not in any of these branches.

## This branch: full-source

Full kernel source exactly as built for cam56 (the last camera fix; the cam57 Wi-Fi experiment was reverted before this snapshot).
No root solution is built into this branch. KernelSU and all tuning live on the branches above.

Known limitation: Wi-Fi, hotspot and Bluetooth do not start by themselves on this branch.
The connectivity driver is built in, but nothing raises `vendor.connsys.driver.ready=yes`,
so the vendor connectivity service waits forever. Camera and fingerprint are unaffected.
Fixes: install the QQ Connsys Ready module (separate repo `onlywos/qq-connsys-ready`) through
a root solution, or use the `ksu` branch, where the ready flag is planted in the kernel
(TUNE15) and Wi-Fi starts on its own.
