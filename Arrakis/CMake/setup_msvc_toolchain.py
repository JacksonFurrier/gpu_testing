#!/usr/bin/env python2
# -*- coding: utf-8 -*-

import os
import io
import subprocess
import argparse
import re
import sys


def install_and_import(package):
    import importlib
    try:
        importlib.import_module(package)
    except ImportError as e:
        print(e, 'trying install it')
        import pip
        pip.main(['install', package])
    globals()[package] = importlib.import_module(package)


install_and_import('six')

# https://docs.microsoft.com/hu-hu/cpp/build/setting-the-path-and-environment-variables-for-command-line-builds

path_re = re.compile(r"(path)=(.*)", re.IGNORECASE)
environment_variables_re = [
    path_re,
    re.compile(r"(winddir|systemroot|devenvdir|extensionsdkdir" +
               r"|include|lib|libpath|ucrtversion"
               r"|universalcrtsdkdir|temp|tmp)=(.*)",
               re.IGNORECASE),
    re.compile(r"(framework[^=]*)=(.*)", re.IGNORECASE),
    re.compile(r"(vc[^=]*)=(.*)", re.IGNORECASE),
    re.compile(r"(visualstudio[^=]*)=(.*)", re.IGNORECASE),
    re.compile(r"(vs[^=]+)=(.*)", re.IGNORECASE),
    re.compile(r"(windows[^=]*)=(.*)", re.IGNORECASE),
    re.compile(r"(__[^=]+)=(.*)", re.IGNORECASE)
]

if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    # [arch] [platform_type] [winsdk_version] [-vcvars_ver=vc_version]
    parser.add_argument("--arch", required=True)
    parser.add_argument("--vs-path", required=True)
    parser.add_argument("--out", required=True)
    args = parser.parse_args()

    check_output_extra_param = {}
    if sys.version_info.major >= 3:
        check_output_extra_param['encoding'] = 'utf8'

    output = subprocess.check_output([
        args.vs_path,
        args.arch,
        "&&",
        "SET"
    ], shell=True, stderr=subprocess.STDOUT, **check_output_extra_param)

    envs = {}
    path = None
    for line in output.splitlines():
        for r in environment_variables_re:
            m = r.match(line)
            if m:
                envs[m.group(1)] = m.group(2)
                if r == path_re:
                    path = m.group(2)
                break

    env_filename = args.out
    with io.open(env_filename, "w") as f:
        for k, v in six.iteritems(envs):
            f.write(k + u"=" + v + "\0")
        f.write(u"\0")

    tool_dir = None
    for p in path.split(os.pathsep):
        if os.path.exists(os.path.join(p, "cl.exe")):
            assert(os.path.exists(os.path.join(p, "link.exe")))
            tool_dir = p
            break
    assert(tool_dir)

    sys.stdout.write(tool_dir.replace('\\', '/'))

    sys.exit(0)
