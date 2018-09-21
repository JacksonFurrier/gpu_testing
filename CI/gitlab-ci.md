# Using gitlab-ci

Set [runner job timeout](https://gitlab.com/gitlab-org/gitlab-ce/merge_requests/17221).

## Creating an Ubuntu 18 server image to be a gitlab-ci slave

- Install ubuntu 18 server (dont waste too much space , memory and proc).

Then

- Install additional [stuffs](https://www.techrepublic.com/article/how-to-install-virtualbox-guest-additions-on-a-gui-less-ubuntu-server-host/)
- `$ sudo apt update ; sudo apt upgrade -y`
- `$ sudo apt install git python cmake -y`
- `$ lsb_release -a`
- `# $ sudo add-apt-repository "deb http://apt.llvm.org/bionic/ llvm-toolchain-bionic-6.0 main"`
- `$ sudo add-apt-repository "deb http://apt.llvm.org/bionic/ llvm-toolchain-bionic-7 main"`
- `$ wget -O - https://apt.llvm.org/llvm-snapshot.gpg.key|sudo apt-key add -`
- `$ sudo apt-get update`
- `# $ sudo apt install -y clang-6 clang++-6`
- `$ sudo apt install -y clang-7 clang++-7`
- `$ sudo apt install -y libc++-7-dev libc++abi-7-dev`
- `$ sudo add-apt-repository universe`
- `$ sudo apt update`
- `$ sudo apt install -y libsdl2-dev`
- `$ sudo apt install -y ninja-build`
- `$ sudo apt install -y mailutils`

Installing gitlab-ci runner

- `$ sudo apt install -y gitlab-runner` [link](https://docs.gitlab.com/runner/install/linux-repository.html)

Set up SSH_PRIVATE_KEY variable for Arrakis build. (This has to be done once. You probably don't need it.)

- [Also need a private key](https://docs.gitlab.com/ce/ci/ssh_keys/README.html)
- [This is also useful.](https://stackoverflow.com/questions/25689231/getting-gitlab-ci-to-clone-private-repositories/38570269#38570269)

NOTE: @mate.pek has a TEMPLATE which can be easily clonned. This case one can start with the following.

- `$ sudo gitlab-runner stop`
- `$ sudo gitlab-runner register`
  Type: shell [link](https://docs.gitlab.com/runner/register/index.html)
  Example for a set of tags: arrakis-build, arrakis-test, linux64, ubuntu64
- `$ sudo gitlab-runner start`

REMARK: The private ssh key should end with 1 enter (not 2 or zero) AND can't be protected. (It is possibly a gitlab bug.)
REMARK: Because of SPIRV-Cross submodule, the SSH_PRIVATE_KEY owner has to be at least a Reporter for SPIRV-Cross.

REMARK: There is an error in clang++ which cause problem to compile `std::variant`.
`/usr/include/c++/7.3.0/variant` has to patched accoring to
[stackoverflow discussion](https://stackoverflow.com/questions/46506387/getstring-for-variants-fail-under-clang-but-not-g).

```
public: using _Base::_M_u;
```

It seems it is working.

### Refreshing

- `$ sudo apt update; sudo apt upgrade`

## Creating a Window 10 image to be a gitlab-ci slave

- Install Windows 10 Pro (not N) from iso.
- Install
  - "Build Tools for Visual Studio 2017"
  - CMake ^3.10
    - Add CMake to the system PATH for all users
  - ninja (Make sure, that ninja is accessible from the PATH)
  - clang ^7
    - Add LLVM to the system PATH for all users
  - git
  - python 3 x64
    - Advanced:
      - Install for all users
      - Add python to environment variables
- Install [gitlab-runner](https://docs.gitlab.com/runner/install/windows.html)
- https://struanclark.com/blog/adding-ssh-key-windows-system-account-git

Workaround: Set aup a user and place the private key into the .ssh directory.
Install service with `gitlab-runner install --user ".\ENTER-YOUR-USERNAME" --password "ENTER-YOUR-PASSWORD"`

> REMARK: This wasn't sufficient. I had to open the `Windows Service Manager` and manually set the password again and start the service there.

## Notes:

It seems it requires around a hundred MB RAM