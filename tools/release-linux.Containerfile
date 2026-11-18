# Build environment for the Linux release (tools/release.sh): Ubuntu 22.04,
# so the binary runs on glibc 2.35 and newer.
FROM docker.io/library/ubuntu:22.04
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
	cmake ninja-build g++ make ca-certificates libx11-dev libxext-dev libxrandr-dev libxcursor-dev \
	libxi-dev libxss-dev libxfixes-dev libwayland-dev libxkbcommon-dev libegl1-mesa-dev \
	libgles2-mesa-dev libdecor-0-dev libpulse-dev libasound2-dev libdbus-1-dev libudev-dev \
	&& rm -rf /var/lib/apt/lists/*
