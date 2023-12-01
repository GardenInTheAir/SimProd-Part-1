setup() {
    dir="$( cd "$( dirname "$BATS_TEST_FILENAME" )" >/dev/null 2>&1 && pwd )"
    PATH="$dir/../src:$PATH"
    load '../external/bats-support/load'
    load '../external/bats-assert/load'
}

function no_stderr {
    "$@" 2>/dev/null
}

# Basic usage
# -----------

@test "simprod scenario succeeds" {
    run ./simprod scenario
    assert_success
}

@test "simprod scenario prints an empty JSON scenario" {
    run ./simprod scenario
    assert_line "{"
    assert_line --partial '"timeline": {'
    assert_line --partial '"future-durations": []'
    assert_line --partial '"plants": []'
    assert_line --partial '"zones": []'
    assert_line "}"
}

@test "simprod scenario scenario.json prints the content of scenario.json" {
    ./simprod scenario examples/scenario.json > $BATS_TMPDIR/scenario.json
    diff -s examples/scenario.json $BATS_TMPDIR/scenario.json
}

# With sub-command "-t"
# ---------------------

@test "simprod scenario sub-command '-t' alone succeeds" {
    run ./simprod scenario examples/scenario.json -t
    assert_success
}

@test "simprod scenario sub-command '-t' alone print the values picked from the input file" {
    run ./simprod scenario examples/scenario.json -t
    assert_line --partial '"timeline": {'
    assert_line --partial '"links": ['
    assert_line --partial '"id": "L_MANIC->SUD",'
    assert_line "}"
}

@test "simprod scenario sub-command '-t' with option 'json' succeeds" {
    run ./simprod scenario examples/scenario.json -t json
    assert_success
}

@test "simprod scenario sub-command '-t' with option 'json' gives same result as '-t' alone" {
    ./simprod scenario examples/scenario.json -t > $BATS_TMPDIR/t-alone.json
    ./simprod scenario examples/scenario.json -t json > $BATS_TMPDIR/t-json-alone.json
    diff -s $BATS_TMPDIR/t-alone.json $BATS_TMPDIR/t-json-alone.json
}

@test "simprod scenario sub-command '-t' with option 'dot' succeeds" {
    run ./simprod scenario examples/scenario.json -t dot
    assert_success
}

@test "simprod scenario sub-command '-t' with option 'dot' prints the values picked from the input file" {
    run ./simprod scenario examples/scenario.json -t dot
    assert_line --partial 'label="{ Timeline'
    assert_line --partial 'label="{ Link L_MANIC->SUD }"'
}

# With wrong argument
# -------------------

@test "simprod scenario with too many arguments fails" {
    run ./simprod scenario a b
    assert_failure
    assert_line --partial 'Too many arguments'
}

@test "simprod scenario with invalid JSON filepath fails" {
    run ./simprod scenario non-existing.json
    assert_failure
    assert_line --partial 'No such file'
}

@test "simprod scenario with too many arguments for the sub-command '-t' fails" {
    run ./simprod scenario examples/scenario.json -t dot other
    assert_failure
    assert_line --partial 'Too many arguments'
}
