# A23 4.19 `resolve_btfids` host tool

This private copy of `resolve_btfids` and libbpf is based on Linux v6.1.
The BTF emitted by the available pahole (v1.32) contains `BTF_KIND_ENUM64`,
which the older libbpf copies in this 4.19 tree cannot parse. The resolver
uses its matching private BPF/BTF UAPI headers; these headers are only used
to build this host utility and are not installed as kernel UAPI.

The kernel build builds this tool under `O=.../tools/bpf/resolve_btfids`
when both `CONFIG_BPF` and `CONFIG_DEBUG_INFO_BTF` are enabled. This is a
build-time compatibility fix; it does not add ARM64 BPF trampoline or text
patching support.
