project('jp2-pixbuf-loader', 'c', version: '0.1.0')
gdk_pixbuf = dependency('gdk-pixbuf-2.0', method: 'pkg-config')
gdk_pixbuf_moduledir = gdk_pixbuf.get_pkgconfig_variable('gdk_pixbuf_moduledir')
# gdk-pixbuf < 2.40 (e.g. EL8) does not define the gdk_pixbuf_query_loaders pkg-config variable
gdk_pixbuf_query_loaders = gdk_pixbuf.get_pkgconfig_variable('gdk_pixbuf_query_loaders', default: 'gdk-pixbuf-query-loaders')
gdk_pixbuf_query_loaders_candidates = [gdk_pixbuf_query_loaders, gdk_pixbuf_query_loaders+'-32', gdk_pixbuf_query_loaders+'-64', 'gdk-pixbuf-query-loaders-64', 'gdk-pixbuf-query-loaders']
if get_option('gdk_pixbuf_query_loaders_path') != ''
    gdk_pixbuf_query_loaders_candidates = [get_option('gdk_pixbuf_query_loaders_path')] + gdk_pixbuf_query_loaders_candidates
endif
gdk_pixbuf_query_loaders = find_program(gdk_pixbuf_query_loaders_candidates, required: false)

openjpeg = dependency('libopenjp2')

pixbuf_loader_openjpeg = shared_library(
    'pixbufloader-jp2',
    'src/io-jp2.c',
    include_directories: 'src/',
    dependencies: [gdk_pixbuf, openjpeg],
    install: true,
    install_dir: gdk_pixbuf_moduledir,
)

if get_option('tests')
    subdir('tests')
endif
