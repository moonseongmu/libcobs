project('cobs', 'c', meson_version: '>=1.1', default_options: ['c_std=c23'])

src = []
inc = []

c_args = [
    '-Wall',
    '-Wextra',
    '-Wshadow',
    '-Wdouble-promotion',
    '-fno-common',
]

#build executable
library(
    meson.project_name(),
    src,
    include_directories: inc,
    c_args: c_args,
)