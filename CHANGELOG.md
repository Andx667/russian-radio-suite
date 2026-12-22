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

## [1.2.0] - 2026-12-22

### Added

* Common - Add optional radio batteries for the R-187P1, R-107 and R-105D, off by default: they drain while a radio is on, an empty radio switches off, and they are swapped with a battery button in the radio window or with ACE3; racks and radio stations power their radio and charge its battery (#10) by Andx

## [1.1.0] - 2026-12-12

### Added

* R-123M - Add the R-123M as an ACRE2 vehicle radio (20-51.5 MHz, 20 W), with a radio window, a rack for vehicles and a radio station to place in Eden and Zeus (#8) by Andx

## [1.0.2] - 2026-12-07

### Changed

* Common - Change the radio stations and racks to transmit through ACRE2's vehicle antenna (2.7 m vehicle whip) instead of the radio's own whip, like M3TR Radio Suite's and ER-315 Radio's racks by Andx

### Fixed

* R-107, R-105D - Fix the stations' Racks menu entry repeating the station name: it now reads e.g. "R-107 (R-107 Rack)", like ACRE2's "Dash (AN/VRC-103)" (#5) by Andx

## [1.0.1] - 2026-12-05

### Fixed

* R-187P1, R-107, R-105D - Fix the ACE arsenal showing "?" for the radios' frequency range and transmit power, no effective range, and "No" for the external speaker (#1) by Andx
* R-187P1, R-107, R-105D - Fix a script error and a dropped transmission when two radios reach a receiver at exactly the same signal strength (#2) by Andx

## [1.0.0] - 2026-12-02

### Added

* R-187P1 - Add the R-187P1 Azart handheld as an ACRE2 radio (27-520 MHz, 4 W, radio window with its keypad and colour screen, ground spike antenna) by Andx
* R-107 - Add the R-107 manpack as an ACRE2 radio (20-52 MHz, 1 W, channel knob and power switch in the radio window, ground spike antenna) and a placeable R-107 radio station with the radio in an ACRE2 rack by Andx
* R-105D - Add the R-105D manpack as an ACRE2 radio (36-46.1 MHz, 1 W, channel knob and power switch in the radio window, ground spike antenna) and a placeable R-105D radio station with the radio in an ACRE2 rack by Andx
* Main - Add Russian translations of the item names by Andx
