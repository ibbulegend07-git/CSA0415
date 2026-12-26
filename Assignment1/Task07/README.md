# Task 7 – System Programs, Design and Implementation

This task evaluates system-program categories, policy versus mechanism, implementation-language choices, the Linux boot sequence, loadable kernel modules and an assembly-only kernel alternative.

The boot sequence is:
1. Power on; BIOS/UEFI firmware initializes hardware and selects a boot device.
2. Boot loader loads the kernel and initramfs.
3. Kernel initializes CPU, memory and drivers, then mounts the root filesystem.
4. Kernel starts PID 1 (systemd on this Debian system).
5. systemd starts services and configures networking.
6. Metro control-room services become available.

See the Task 5–7 PDF report for the complete analysis and boot diagram text.