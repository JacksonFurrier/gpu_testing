## Arrakis

[![pipeline status](https://gitlab.com/ZenoVisionLimited/Arrakis/badges/feature-RHI-FrameGraph/pipeline.svg)](https://gitlab.com/ZenoVisionLimited/Arrakis/commits/feature-RHI-FrameGraph)
[![coverage report](https://gitlab.com/ZenoVisionLimited/Arrakis/badges/feature-RHI-FrameGraph/coverage.svg)](https://gitlab.com/ZenoVisionLimited/Arrakis/commits/feature-RHI-FrameGraph)

The repo of newer done, in all of its highness.

"You must unleash what you have learned" Yoda

![Yoda](http://vignette2.wikia.nocookie.net/starwars/images/d/d6/Yoda_SWSB.png/revision/latest?cb=20160427151048&path-prefix=hu)

# Downloading and Building

## Requirements:

- [git](https://git-scm.com) ^3.18 and understanding the basics of git. ([Check this awesome tutorial!](https://learngitbranching.js.org/))
- [python](https://www.python.org/) ^2.0 or ^3.0
- [cmake](https://cmake.org/) ^3.12
- [clang](http://releases.llvm.org) ^6.0.0
- [ninja](https://ninja-build.org/) ^1.8.2
- access right to [Zeno Vision Limited / Arrakis](https://gitlab.com/ZenoVisionLimited/Arrakis) repository
- access right to [Zeno Vision Limited / SPIRV-Cross](git@gitlab.com:ZenoVisionLimited/spirv-cross.git) repository

## Setting up

- [Generate](https://docs.gitlab.com/ee/ssh/) and [add](https://docs.gitlab.com/ee/gitlab-basics/create-your-ssh-keys.html) and ssh key to your gitlab account.
- cmd: `$ git config --global user.name "<Your full name>"`
- cmd: `$ git config --global user.email "<Your email address>"`
- cmd: `$ git config --global branch.autosetuprebase always`

## Downloading

```
git clone --recurse-submodules git@gitlab.com:ZenoVisionLimited/Arrakis.git
```

This will initilize and fetch the repo and it's submodules.

## Building

1. Navigate to the oputput directory (Typically this is `Arrakis/build/Debug` or `Arrakis/out/debug`): `cd Arrakis/build/Debug`
2. Run `cmake` to generate `ninja` files (from the output directory): `cmake -G Ninja ../..`
3. Run `ninja` to build: `ninja`

## Useful

- If you are not fond of VIM but Notepad++: `$ git config --global core.editor "'C:/Program Files/Notepad++/notepad++.exe' -multiInst -nosession"`

- Additional `~/.gitconfig` settings:

```
[alias]
    graph = log --graph --oneline --decorate
    k = !gitk --date-order
    st = status
    suu = submodule update --init --recursive
    lg1 = log --graph --abbrev-commit --decorate --format=format:'%C(bold blue)%h%C(reset) - %C(bold green)(%ar)%C(reset) %C(white)%s%C(reset) %C(dim white)- %an%C(reset)%C(bold yellow)%d%C(reset)' --all
    lg2 = log --graph --abbrev-commit --decorate --format=format:'%C(bold blue)%h%C(reset) - %C(bold cyan)%aD%C(reset) %C(bold green)(%ar)%C(reset)%C(bold yellow)%d%C(reset)%n''          %C(white)%s%C(reset) %C(dim white)- %an%C(reset)' --all
    lg3 = log --graph --abbrev-commit --decorate --date=relative --all
    last = log -1 --stat
    cp = cherry-pick
    co = checkout
    cl = clone
    ci = commit
    br = branch
    unstage = reset HEAD --
    dc = diff --cached
[color]
    ui = true
[credential]
    helper = cache --timeout=3600
```

- `git config --global diff.submodule log`

- Beyond Compare or WinMerge. Example `~/.gitconfig` settings:

```
[merge]
    tool = bc3
[mergetool]
    keeptemporaries = false
    keepbackups = false
    prompt = false
    trustexitcode = false
[difftool "bc3"]
    cmd = \"c:\\Program Files\\Beyond Compare 4\\BCompare.exe\" \"$LOCAL\" \"$REMOTE\"
[mergetool "bc3"]
    cmd = \"c:\\Program Files\\Beyond Compare 4\\BCompare.exe\" \"$LOCAL\" \"$REMOTE\" \"$BASE\" \"$MERGED\"
    trustExitCode = true
```

- Working with submodules ([details](https://git-scm.com/book/en/v2/Git-Tools-Submodules):
  - `$ git config --global push.recurseSubmodules check`
  - `$ git config alias.sdiff '!'"git diff && git submodule foreach 'git diff'"`
  - `$ git config alias.spush 'push --recurse-submodules=on-demand'`
  - `$ git config alias.supdate 'submodule update --remote --rebase'`

# Contact

- Adam Istvan Szucs
  - szucs.adamistvan.89@gmail.com :subject[Arrakis]
