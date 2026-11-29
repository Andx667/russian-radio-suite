# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

<!-- TEMPLATE: `hemtt publish` looks up the entry whose heading exactly
matches the current project version (see .hemtt/project.toml's
[version] / addons/main/script_version.hpp) -- so before publishing,
rename "[Unreleased]" below to "[X.Y.Z] - YYYY-MM-DD" matching that
version, and start a fresh empty [Unreleased] section above it. -->

## [Unreleased]

### Changed

* Common - Change the shared channel plan to 8 channels per preset, 0.25 MHz apart, 36.000-45.250 MHz in all, so every preset lies in each radio's real band by Andx

### Added

* R-107 - Add the R-107 manpack as an ACRE2 radio (20-52 MHz, 1 W, channel knob and power switch in the radio window) and a placeable R-107 radio station with the radio in an ACRE2 rack by Andx
* R-105D - Add the R-105D manpack as an ACRE2 radio (36-46.1 MHz, 1 W, channel knob and power switch in the radio window) and a placeable R-105D radio station with the radio in an ACRE2 rack by Andx

## [1.0.0] - 2026-11-29

### Added

* R-187P1 - Add the R-187P1 Azart handheld as an ACRE2 radio (27-520 MHz, 4 W, radio window with its keypad and colour screen, ground spike antenna) by Andx
