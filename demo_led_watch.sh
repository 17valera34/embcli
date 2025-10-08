#!/bin/bash
# Демонстрация работы LED и кнопки

SCRIPT_DIR=$(dirname "$(realpath "$0")")
CLI="$SCRIPT_DIR/cli"

echo "Запуск CLI для демонстрации LED и кнопки..."
"$CLI" <<EOF
led 4 on
led 17 on
btn 27 watch
EOF
