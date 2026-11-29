add_executable(ClipsInfoModelRulemachine1_test_list_01
	test01.c
)
target_link_libraries(ClipsInfoModelRulemachine1_test_list_01
	ClipsInfoModelRulemachine1
	ClipsInfoModelRulemachine1_list
)

set(testname "ClipsInfoModelRulemachine1::test_list::test01")
add_test(NAME "${testname}"
	COMMAND ClipsInfoModelRulemachine1_test_list_01
)
set_property(TEST "${testname}" PROPERTY LABELS "ClipsInfoModelRulemachine1")
