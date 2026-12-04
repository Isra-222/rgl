add_library(rglAsm STATIC
	_start_x86.s
)

target_compile_options(rglAsm PRIVATE
	$<$<COMPILE_LANGUAGE:ASM>:-Wno-unused-command-line-argument>
)