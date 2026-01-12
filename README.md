# Digital Circuit Log Analyzer

## Overview
Digital design tools often generate large text-based logs containing information about circuit modules, signals, and timing events. Analyzing these logs programmatically helps identify patterns, inefficiencies, and potential design issues such as rapid toggling (glitches) and gate overuse.

This project implements a lightweight C++ utility that reads a digital circuit log file and generates detailed reports on gate usage, signal activity, and glitch detection.

## Problem Statement
Manual analysis of circuit logs is time-consuming and error-prone, especially as the complexity and size of designs grow. Automation is essential to quickly extract meaningful insights from massive logs.

## Solution
The program reads a time-stamped log file containing signal and gate information, counts gate occurrences, tracks per-signal event counts, and detects glitches based on a configurable timing threshold. It outputs clear and concise reports that help engineers identify critical hotspots and anomalies in their design.

## Features
- Parses time-stamped digital circuit simulation logs
- Tracks per-gate usage and flags overused gates
- Tracks per-signal event counts and detects rapid toggling (glitches)
- Processes large logs efficiently with line-by-line streaming
- Supports configurable glitch detection threshold via command-line arguments

## Tech Stack
- C++
- STL (`unordered_map`, `string`, `stringstream`)
- File I/O and command-line argument parsing

## Build and Execution
Compile using a standard C++ compiler (e.g., g++):

```bash
g++ main.cpp -o analyzer
