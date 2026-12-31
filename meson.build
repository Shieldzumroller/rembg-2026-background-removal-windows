project('rembg_2026', 'c', version : '2.0.100', default_options : ['c_std=c11', 'warning_level=2'])

c = meson.get_compiler('c')
deps = [dependency('dl')]

executable('rembg_2026', 'bin/main.c', 'src/events.c', dependencies : deps, install : true)
