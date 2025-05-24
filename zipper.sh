#!/usr/bin/env bash
cd "$(dirname "$0")"

student_id=
zip_name=${student_id}_Project2.zip
if [ -f $zip_name ]; then
    rm $zip_name
fi
make clean
zip $zip_name -r . -x zipper.sh -x ".vscode/*" -x "levels/*" -x "testcases/*" -x "outputs/*" -x "curses_test/*"
