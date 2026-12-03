add_project_arguments('-D_POSIX_C_SOURCE=200112L', language: 'c')
add_project_arguments('-D_POSIX_C_SOURCE=200112L', language: 'cpp')
cc = meson.get_compiler('c')

libdl = cc.find_library('dl', required: false)
libm = cc.find_library('m', required: false)

dir = include_directories('.')


fossil_si_lib = library('fossil_si',
    files(
        'nlp.c',
        'chat.c',
        'anomaly.c',
        'search.c',
        'prompt.c',
        'agent.c'),
    install: true,
    dependencies: [dependency('threads'), libdl, libm],
    include_directories: dir)

fossil_si_dep = declare_dependency(
    link_with: [fossil_si_lib],
    include_directories: dir)

meson.override_dependency('fossil-si', fossil_si_dep)