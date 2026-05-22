project('networked-cache', 'c')

inc_dirs = include_directories('include')

glib_dep = dependency('glib-2.0')

source = files(
  'src/main.c',
  'src/parser.c',
  )

executable(
  'networked-cache', 
  source, 
  include_directories: inc_dirs, 
  dependencies: glib_dep
  )

test(
  'parser_test',
  executable(
    'parser_test', 
    ['tests/parser_tests.c', 'src/parser.c'], 
    include_directories: inc_dirs, 
    dependencies: glib_dep
    )
  )
