set(testsuffix "ClipsInfoModelRulemachine1::literals::")

set(exename ClipsInfoModelRulemachine1_test_literals_A)

add_executable(${exename}
	testa.c
)
target_link_libraries(${exename}
	ClipsInfoModelRulemachine1_literals
)


foreach(x IN ITEMS "00")
	set(testname "${testsuffix}test${x}")
	add_test(NAME "${testname}" COMMAND ${exename}
		ARGS
		"--test${x}"
	)
	set_property(TEST ${testname} PROPERTY LABELS "ClipsInfoMopelRulemachine1")
endforeach()
