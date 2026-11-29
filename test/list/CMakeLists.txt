add_executable(ClipsInfoModelRulemachine1_test_list_00
	test00.c
)
target_link_libraries(ClipsInfoModelRulemachine1_test_list_00
	ClipsInfoModelRulemachine1
	ClipsInfoModelRulemachine1_list
)

set(testname "ClipsInfoModelRulemachine1::test_list::test00")
add_test(NAME "${testname}"
	COMMAND ClipsInfoModelRulemachine1_test_list_00
)
set_property(TEST "${testname}" PROPERTY LABELS "ClipsInfoModelRulemachine1")

include(test01.cmake)
