#!/usr/bin/env sh

exec guix shell cmake cmocka clang ninja --max-jobs=4 --
