# QQ Kernel — Oppo A12

> Personalized build for one specific Oppo A12 (MT6765, vendor A71, GSI LineageOS 19.1). Not a general release; flash at your own risk.

Custom kernel 4.9.117 for the Oppo A12 (MT6765, vendor A71), running GSI LineageOS 19.1 (Android 12L).
Base: KAGA-KOKO/Kernel_CPH2083 `stable`, defconfig `oppo6765_19451_defconfig`.

Working (phone-confirmed, cam56): front/rear camera + video, Wi-Fi/hotspot/Bluetooth, fingerprint.

## Branches

- `full-source` — cam56 full source snapshot. No KernelSU, no tuning.
- `ksu` — `full-source` + KernelSU. No tuning.
- `ksu-tuning` — `ksu` + tuning TUNE1–TUNE15. Current stable.
- `bakasu-tuning` — tuning base with BakaSU instead of KernelSU biasa.

## This branch: bakasu-tuning

Same tuning base as `ksu-tuning` (CPU big 2.383 GHz / small 1.901 GHz, GPU 730/580/400 MHz, TCP BBR + fq_codel, KSM, BFQ, DT2W), root via BakaSU with manual hooks. `CONFIG_KALLSYMS_ALL=y`.

Phone-confirmed 2026-12-31 (BakaSU3, md5 `8829c5bc8e2465aa804a79ca990d90a1`): boots, modules work, Wi-Fi auto-starts, normal reboot works.

Notes:
- BakaSU `ksud` does not mount `modules.img`; modules live as plain directories in `/data/adb/modules`. Migrating from KernelSU biasa means extracting modules out of the image first.
- Wi-Fi needs the QQ Connsys Ready module (`onlywos/qq-connsys-ready`) raising `vendor.connsys.driver.ready=yes`; unlike TUNE15, the flag is not planted in this branch's rc.
- The manual reboot hook must only intercept KernelSU's fd-install magic (`0xDEADBEEF`); returning the handler result for a normal reboot rejects it with `-EINVAL` and init aborts on a black screen.
