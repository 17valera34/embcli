#!/bin/bash
# Демонстрация фоновой задачи

SCRIPT_DIR=$(dirname "$(realpath "$0")")
CLI="$SCRIPT_DIR/cli"

echo "Запуск CLI для демонстрации фоновой задачи..."
"$CLI" <<EOF
bg start 4 500000
bg status
bg stop
bg status
EOF

