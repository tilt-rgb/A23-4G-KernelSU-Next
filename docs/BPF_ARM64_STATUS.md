# وضعیت BPF روی A23 (ARM64، Linux 4.19)

این درخت، BPF/LSM را از شاخهٔ topic مبتنی بر 5.10 به کرنل A23 با پایهٔ 4.19
backport کرده است. وجود تنظیمات BPF، BTF و `CONFIG_BPF_LSM` به‌تنهایی به معنی
فعال‌بودن تمام قابلیت‌های tracing روی ARM64 نیست.

## آنچه در سورس وجود دارد

- BPF syscall، verifier، JIT و BTF در تنظیمات/درخت این فورک وجود دارند.
- LSM مربوط به BPF در صورت فعال بودن `CONFIG_BPF_LSM` ساخته می‌شود.
- زیرساخت generic trampoline و `bpf_arch_text_poke()` در BPF core وجود دارد.

## محدودیت ARM64 که هنوز حل نشده

در `arch/arm64/net/bpf_jit_comp.c` این درخت پیاده‌سازی معماری برای
`arch_prepare_bpf_trampoline()` یا `bpf_arch_text_poke()` وجود ندارد. در نتیجه
مسیر generic به stub ضعیف BPF core می‌رسد که `-ENOTSUPP` برمی‌گرداند. بنابراین
قابلیت‌هایی که به این backend نیاز دارند، از جمله BPF `fentry`/`fexit` و attach
دینامیک BPF LSM، با تنظیم config به‌تنهایی تأیید یا فعال نمی‌شوند.

برای تکمیل این قابلیت‌ها باید backend مخصوص ARM64 را با نسخهٔ قدیمی JIT و
text-patching همین کرنل سازگار کرد و selftestهای BPF را روی ARM64 اجرا کرد.
پیاده‌سازی‌های جدیدتر را نمی‌توان بدون تطبیق API و آزمون هم‌زمان مستقیماً
وارد 4.19 کرد.

## اعتبارسنجی

Build کامل `Image modules dtbs` با `CONFIG_DEBUG_INFO_BTF=y` و نیز بدون BTF
موفق شده است. ابزار host-side `resolve_btfids` از libbpf v6.1 استفاده می‌کند؛
این نسخه برای BTF دارای `ENUM64` که با pahole جدید ساخته می‌شود لازم است. این
تغییر فقط ابزار build را به‌روز می‌کند و backend اجرایی ARM64 را اضافه نمی‌کند.
هشدارهای duplicate BTF type names و section mismatch در `rpm_smd_regulator`
در خروجی build باقی می‌مانند و جدا از موفقیت لینک‌اند.

Build موفق فقط سازگاری کامپایل را نشان می‌دهد. تست اجرای BPF، attach برنامه‌های
tracing/LSM و تست بوت/عملکرد روی SM-A235F موارد جداگانه‌اند.
