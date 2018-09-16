## Creating an Ubuntu 18 server to be a gitlab-ci slave (sketch)

Install ubuntu 18 server (dont waste too much space , memory and proc).

Install requirements:

- Install additional [stuffs](https://www.techrepublic.com/article/how-to-install-virtualbox-guest-additions-on-a-gui-less-ubuntu-server-host/)
- `$ sudo apt update ; sudo apt upgrade -y`
- `$ sudo apt install git python cmake -y`
- `$ lsb_release -a`
- `$ sudo add-apt-repository "deb http://apt.llvm.org/bionic/ llvm-toolchain-bionic-6.0 main"`
- `$ wget -O - https://apt.llvm.org/llvm-snapshot.gpg.key|sudo apt-key add -`
- `$ sudo apt update`
- `$ sudo apt install -y clang-6 clang++-6`
- `$ sudo add-apt-repository universe`
- `$ sudo apt update`
- `$ sudo apt install -y libsdl2-dev`
- `$ sudo apt install -y ninja-build`

Installing gitlab-ci runner

- `$ sudo apt install -y gitlab-runner` [link](https://docs.gitlab.com/runner/install/linux-repository.html)

Set up SSH_PRIVATE_KEY variable for Arrakis build. (This has to be done once. You probably don't need it.)
- [Also need a private key](https://docs.gitlab.com/ce/ci/ssh_keys/README.html)
- [This is also useful.](https://stackoverflow.com/questions/25689231/getting-gitlab-ci-to-clone-private-repositories/38570269#38570269)

NOTE: @mate.pek has a TEMPLATE which can be easily clonned. This case one can start with the following.

- `$ sudo gitlab-runner stop`
- `$ sudo gitlab-runner register` (Type: shell) [link](https://docs.gitlab.com/runner/register/index.html)
- `$ sudo gitlab-runner start`

REMARK: The private ssh key should end with 1 enter (not 2 or zero) AND can't be protected. (It is possibly a gitlab bug.)
REMARK: Because of SPIRV-Cross submodule, the SSH_PRIVATE_KEY owner has to be at least a Reporter for SPIRV-Cross.

Set [runner job timeout](https://gitlab.com/gitlab-org/gitlab-ce/merge_requests/17221).
Once: Set the project's timeout to a big number because our runner aren't works on the weekend and at night. (for now)

## Notes:
It seems it requires around a hundred MB RAM