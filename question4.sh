#!/bin/bash
read -p "Enter filename: " file
if [ -f "$file" ]; then
    cat "$file"
else
    echo "File not found"
fi
