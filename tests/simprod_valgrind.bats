setup() {
    DIR="$( cd "$( dirname "$BATS_TEST_FILENAME" )" >/dev/null 2>&1 && pwd )"
    PATH="$DIR/../src:$PATH"
    load '../external/bats-support/load'
    load '../external/bats-assert/load'
}

function no_stderr {
    "$@" 2>/dev/null
}

# Valgrind without argument
# -------------------------

@test "Valgrind simprod without argument succeeds" {
    run valgrind --leak-check=full ./simprod
    assert_equal $status 0
}


@test "Valgrind simprod without argument prints that all heap blocks were freed" {
    run valgrind --leak-check=full ./simprod
    assert_line --partial "All heap blocks were freed"
}

# Valgrind with target
# --------------------

@test "valgrind simprod with target plan without arguments succeeds" {
    run valgrind --leak-check=full ./simprod plan
    assert_equal $status 0
}

@test "Valgrind simprod with target plan prints that all heap blocks were freed" {
    run valgrind --leak-check=full ./simprod plan
    assert_line --partial "All heap blocks were freed"
}

@test "valgrind simprod with target scenario without arguments succeeds" {
    run valgrind --leak-check=full ./simprod scenario
    assert_equal $status 0
}

@test "Valgrind simprod with target scenario prints that all heap blocks were freed" {
    run valgrind --leak-check=full ./simprod scenario
    assert_line --partial "All heap blocks were freed"
}

# Valgrind with wrong target
# --------------------------

@test "Valgrind simprod with wrong target" {
    run valgrind --leak-check=full ./simprod wrong-target
    assert_failure
}

# Valgrind target plan with arguments
# -----------------------------------

@test "valgrind simprod with target plan with argument plan.json succeeds and all heap blocks were freed" {
    run valgrind --leak-check=full ./simprod plan ../examples/plan.json
    assert_equal $status 0
    assert_line --partial "All heap blocks were freed"
}

@test "valgrind simprod with target plan with argument scenario.json fails" {
    run valgrind --leak-check=full ./simprod plan ../examples/scenario.json
    assert_failure
}

@test "valgrind simprod with target plan with argument scenario.json exits with reachable blocks and no errors" {
    run valgrind --leak-check=full ./simprod plan ../examples/scenario.json
    assert_line --partial "ERROR SUMMARY: 0 errors"
    assert_line --partial "Reachable blocks"
}

@test "valgrind simprod with target plan with argument simulation.json fails" {
    run valgrind --leak-check=full ./simprod plan ../examples/simulation.json
    assert_failure
}

@test "valgrind simprod with target plan with argument simulation.json exits with reachable blocks and no errors" {
    run valgrind --leak-check=full ./simprod plan ../examples/simulation.json
    assert_line --partial "ERROR SUMMARY: 0 errors"
    assert_line --partial "Reachable blocks"
}

# Valgrind target scenario with arguments
# -----------------------------------

@test "valgrind simprod with target scenario with argument plan.json succeeds and all heap blocks were freed" {
    run valgrind --leak-check=full ./simprod scenario ../examples/plan.json
    assert_equal $status 0
    assert_line --partial "All heap blocks were freed"
}

@test "valgrind simprod with target scenario with argument scenario.json succeeds and all heap blocks were freed" {
    run valgrind --leak-check=full ./simprod scenario ../examples/scenario.json
    assert_equal $status 0
    assert_line --partial "All heap blocks were freed"
}

@test "valgrind simprod with target scenario with argument simulation.json fails" {
    run valgrind --leak-check=full ./simprod scenario ../examples/simulation.json
    assert_failure
}

@test "valgrind simprod with target scenario with argument simulation.json exits with reachable blocks and no errors" {
    run valgrind --leak-check=full ./simprod scenario ../examples/simulation.json
    assert_line --partial "Reachable blocks"
    assert_line --partial "ERROR SUMMARY: 0 errors"
}

# Valgrind targets with wrong arguments
# -------------------------------------

@test "valgrind simprod with target plan with wrong argument fails" {
    run valgrind --leak-check=full ./simprod plan wrong-arg
    assert_failure
}

@test "valgrind simprod with target plan with wrong argument prints that all heap blocks were freed" {
    run valgrind --leak-check=full ./simprod plan wrong-arg
    assert_line --partial "All heap blocks were freed"
}

@test "valgrind simprod with target scenario with wrong argument fails" {
    run valgrind --leak-check=full ./simprod scenario wrong-arg
    assert_failure
}

@test "valgrind simprod with target scenario with wrong argument prints that all heap blocks were freed" {
    run valgrind --leak-check=full ./simprod scenario wrong-arg
    assert_line --partial "All heap blocks were freed"
}

@test "valgrind simprod with target plan with more than one argument fails" {
    run valgrind --leak-check=full ./simprod plan arg1 arg2
    assert_failure
}

@test "valgrind simprod with target plan with more than one argument prints that all heap blocks were freed" {
    run valgrind --leak-check=full ./simprod plan arg1 arg2
    assert_line --partial "All heap blocks were freed"
}

@test "valgrind simprod with target scenario with more than one argument fails" {
    run valgrind --leak-check=full ./simprod scenario arg1 arg2
    assert_failure
}

@test "valgrind simprod with target scenario with more than one argument prints that all heap blocks were freed" {
    run valgrind --leak-check=full ./simprod scenario arg1 arg2
    assert_line --partial "All heap blocks were freed"
}
