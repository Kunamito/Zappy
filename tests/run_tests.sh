#!/bin/bash

make run_server_test &
make -j 2 run_graphical_tests run_ai_tests
test_success=$?
pkill zappy_server
exit $test_success
