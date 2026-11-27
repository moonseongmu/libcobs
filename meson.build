project('libcobs', 'c', meson_version: '>=1.1', default_options: ['c_std=c23'])

src = ['cobs.c']
inc = []

c_args = [
    '-Wall',
    '-Wextra',
    '-Wshadow',
    '-Wdouble-promotion',
    '-fno-common',
]

#build executable
libcobs = library(
    meson.project_name(),
    src,
    include_directories: inc,
    c_args: c_args,
)

unity_inc = include_directories('test/unity')
unity_lib = static_library(
    'unity',
    'test/unity/unity.c',
    include_directories: unity_inc,
    c_args: c_args,
)

test_exe = executable(
    'unit_test',
    ['test/test_cobs.c', 'cobs.c'],
    include_directories: [unity_inc],
    link_with: [unity_lib, libcobs],
)

test('unit test', test_exe)