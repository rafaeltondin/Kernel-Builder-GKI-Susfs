#!/usr/bin/env bash
# scripts/custom_patches.sh
# Source code modifications and C/Header tweaks
# (Note: Kconfig modifications belong in scripts/configure_kconfigs.sh via Bazel fragments)

set -euo pipefail

echo ">>> Applying custom source code patches..."

REPO_ROOT="$(cd "$(dirname "$0")/.." && pwd)"
KERNEL_SRC="kernel_workspace/common"

# ========================================================================
# VCAM INTERCEPT MODULE - Inject into kernel tree
# ========================================================================

VCAM_SRC="$REPO_ROOT/tools/user_source/drivers/media/vcam"
VCAM_DST="$KERNEL_SRC/drivers/media/vcam"

if [ -d "$VCAM_SRC" ]; then
    echo ">>> Injecting vcam_intercept module..."

    # Create destination directory
    mkdir -p "$VCAM_DST"

    # Copy all source files
    cp -rv "$VCAM_SRC"/* "$VCAM_DST/"

    # Add vcam directory to drivers/media/Makefile
    if ! grep -q "vcam" "$KERNEL_SRC/drivers/media/Makefile"; then
        echo "obj-\$(CONFIG_VCAM_INTERCEPT) += vcam/" >> "$KERNEL_SRC/drivers/media/Makefile"
        echo ">>> Added vcam to drivers/media/Makefile"
    fi

    # Add vcam Kconfig to drivers/media/Kconfig
    if ! grep -q "vcam/Kconfig" "$KERNEL_SRC/drivers/media/Kconfig"; then
        # Find the last 'source' line and add after it
        sed -i '/^endmenu/i source "drivers/media/vcam/Kconfig"' "$KERNEL_SRC/drivers/media/Kconfig"
        echo ">>> Added vcam Kconfig to drivers/media/Kconfig"
    fi

    echo ">>> vcam_intercept module injection complete."
else
    echo ">>> No vcam source found in tools/user_source, skipping."
fi

echo ">>> Source code customizations complete."
