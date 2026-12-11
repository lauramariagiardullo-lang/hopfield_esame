# CMake generated Testfile for 
# Source directory: /home/mariavittoria/hopfield_esame
# Build directory: /home/mariavittoria/hopfield_esame/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test([=[final.test]=] "/home/mariavittoria/hopfield_esame/build/final.test")
set_tests_properties([=[final.test]=] PROPERTIES  ENVIRONMENT "LSAN_OPTIONS=suppressions=/home/mariavittoria/hopfield_esame/lsan.supp" _BACKTRACE_TRIPLES "/home/mariavittoria/hopfield_esame/CMakeLists.txt;54;add_test;/home/mariavittoria/hopfield_esame/CMakeLists.txt;0;")
