project('networked-cache', 'c')

inc_dirs = include_directories('include')

glib_dep = dependency('glib-2.0')
gio_dep = dependency('gio-2.0')

sources = files('src/network.c', 'src/parser.c', 'src/utils.c')

dependencies = [glib_dep, gio_dep]

executable(
  'networked-cache',
  ['src/main.c', sources],
  include_directories: inc_dirs,
  dependencies: dependencies,
)

test(
  'parser_test',
  executable(
    'parser_test',
    ['tests/parser_tests.c', sources],
    include_directories: inc_dirs,
    dependencies: dependencies,
  ),
)

test(
  'utils_test',
  executable(
    'utils_test',
    ['tests/utils_tests.c', sources],
    include_directories: inc_dirs,
    dependencies: dependencies,
  ),
)
