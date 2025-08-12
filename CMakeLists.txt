# CMake for PROMMT behaviors module
# Registers source files based on Kconfig options.
cmake_minimum_required(VERSION 3.20.0)

# Ensure Zephyr is present
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(zmk_behaviors_prommt)

# Include public headers if needed
zephyr_include_directories(include)

# Add behavior sources conditionally
target_sources_ifdef(CONFIG_ZMK_BEHAVIOR_PROMMT_SKELETON app PRIVATE src/behaviors/behavior_skeleton.c)
target_sources_ifdef(CONFIG_ZMK_BEHAVIOR_PROMMT_PSEUDO_EXAMPLE app PRIVATE src/behaviors/behavior_pseudo_example.c)
target_sources_ifdef(CONFIG_ZMK_BEHAVIOR_PROMMT_NESTING app PRIVATE src/behaviors/behavior_nesting.c)
