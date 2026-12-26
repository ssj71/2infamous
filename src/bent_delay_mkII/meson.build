#spencer

path = join_paths(get_option('libdir'), 'lv2', 'bent_delay_mkII.lv2')

shared_library(
    'bent_delay_mkII',
    'randlfo.c',
    'envfollow.c',
    'bentdly.c',
    dependencies: [lv2dep, mdep],
    name_prefix: '',
    install: true,
    install_dir: path,
    c_args: '-ffast-math',
    )

bent_delay_test = executable(
    'bent_delay_test',
    'test_bentdly.c',
    'randlfo.c',
    'envfollow.c',
    dependencies: [lv2dep, mdep],
    c_args: '-ffast-math',
    )
test('bent_delay', bent_delay_test)

install_data(
    'manifest.ttl',
    'bent_delay_mkII.ttl',
    install_dir: path,
    )


