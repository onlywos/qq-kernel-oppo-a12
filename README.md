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

Phone-confirmed 2026-12-31 (BakaSU7, md5 `079d37962c1dffc48a228a000b0a0a01`): boots, modules work, Wi-Fi auto-starts, normal reboot works.

Also built in: NoMount v2.4.1 (`CONFIG_NOMOUNT=y`, metamodule ZIP installed separately; system-file injection proven with no mount trace) and SUSFS v1.5.5 (kernel-4.9 branch; sus_path, sus_kstat, spoof uname/cmdline, hide symbols; sus_mount and open_redirect off because NoMount owns mounting/redirect). Manual hook and SUSFS run together; the driver dispatch is adapted to the v1.5.5 API.

Notes:
- BakaSU `ksud` does not mount `modules.img`; modules live as plain directories in `/data/adb/modules`. Migrating from KernelSU biasa means extracting modules out of the image first.
- Wi-Fi needs the QQ Connsys Ready module (`onlywos/qq-connsys-ready`) raising `vendor.connsys.driver.ready=yes`; unlike TUNE15, the flag is not planted in this branch's rc.
- The manual reboot hook must only intercept KernelSU's fd-install magic (`0xDEADBEEF`); returning the handler result for a normal reboot rejects it with `-EINVAL` and init aborts on a black screen.
