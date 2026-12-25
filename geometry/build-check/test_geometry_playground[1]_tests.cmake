add_test([=[YourTest.Test]=]  C:/Users/Akim/Desktop/geometry/build-check/Release/test_geometry_playground.exe [==[--gtest_filter=YourTest.Test]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[YourTest.Test]=]  PROPERTIES DEF_SOURCE_LINE [==[C:\Users\Akim\Desktop\geometry\tests\playground.cpp:6]==] WORKING_DIRECTORY C:/Users/Akim/Desktop/geometry/build-check SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==] TIMEOUT 60)
set(  test_geometry_playground_TESTS YourTest.Test)
