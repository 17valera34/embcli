#!/bin/bash
# Простейший демонстрационный скрипт для embcli

SCRIPT_DIR=$(dirname "$(realpath "$0")")
CLI="$SCRIPT_DIR/cli"

echo "Запуск CLI..."
"$CLI" <<EOF
led 4 on
led 17 toggle
btn 27 state
led 4 off
EOF

