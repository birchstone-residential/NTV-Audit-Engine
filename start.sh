#!/usr/bin/env bash
set -e

export PATH="/opt/cmake/bin:$PATH"
cd /home/birchstonereporting/NTV-Audit-Engine
source /home/birchstonereporting/NTV-Audit-Engine/venv/bin/activate
exec python3 /home/birchstonereporting/NTV-Audit-Engine/scripts/oversee_process.py