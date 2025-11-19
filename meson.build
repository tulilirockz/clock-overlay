project(
  'clock-overlay',
  'c',
  meson_version : '>= 1.3.0',
  version : '0.1',
  default_options : ['warning_level=3'],
)

executable(
  'clock-overlay',
  'clock_overlay.c',
  dependencies : [
    dependency('gtk4-layer-shell-0', version: '>=1.0.0'),
    dependency('gtk4', version: '>=4.20.0')
  ],
  install : true,
)
