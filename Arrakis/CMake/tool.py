#!/usr/bin/env python2
# -*- coding: utf-8 -*-

import sys
import re
import os
import argparse
import subprocess


def ninja_outputs(args):
    output = subprocess.check_output([
        "ninja", "-C", args.out_directory, "-t", "query", os.path.relpath(
            args.path, os.getcwd())
    ], shell=True, stderr=subprocess.STDOUT)
    index = output.find("outputs:")
    if index == -1:
        raise Exception()
    after_output = output[index+len("outputs:")+2:]
    lines = [x.strip() for x in after_output.splitlines()]
    print("Found targets: " + str(lines))
    sys.exit(subprocess.call(["ninja", "-C", args.out_directory] + lines))


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    subparsers = parser.add_subparsers()

    vc_parser = subparsers.add_parser("ninja-outputs")
    vc_parser.add_argument("--path", required=True)
    vc_parser.add_argument("--out-directory", required=True)
    vc_parser.set_defaults(func=ninja_outputs)

    args = parser.parse_args()
    args.func(args)

    sys.exit(0)
