setup() {
    dir="$( cd "$( dirname "$BATS_TEST_FILENAME" )" >/dev/null 2>&1 && pwd )"
    PATH="$dir/../src:$PATH"
    load '../external/bats-support/load'
    load '../external/bats-assert/load'
    tmp_dir="/tmp"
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
    skip
    run ./simprod scenario examples/scenario.json > $tmp_dir/scenario.json
    diff -s $tmp_dir/scenario.json examples/scenario.json
}
