## Creating an Ubuntu 18 server to be a gitlab-ci slave (sketch)

- Install ubuntu 18 server (dont waste too much space , memory and proc)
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

Also need a private key: [Set it.](https://docs.gitlab.com/ce/ci/ssh_keys/README.html)
[This is also useful.](https://stackoverflow.com/questions/25689231/getting-gitlab-ci-to-clone-private-repositories/38570269#38570269)
BEWARE: The private ssh key should end with an enter not 2 or zero AND cant be protected :(
And also, the SPIRV-Cross member has to be at least a Reporter.

- `$ sudo apt install -y gitla-runner` [link](https://docs.gitlab.com/runner/install/linux-repository.html)
- `$ sudo gitlab-runner register` [link](https://docs.gitlab.com/runner/register/index.html)
- `$ sudo gitlab-runner start`

wget https://cmake.org/files/v3.12/cmake-3.12.2-Linux-x86_64.sh
sudo apt-get install git python ninja-build
sudo apt-get install clang-6.0 clang-tools-6.0
sudo apt-get install libsdl2-dev libsdl2-2.0-0 libsdl2-image-dev libsdl-image-2.0-0
