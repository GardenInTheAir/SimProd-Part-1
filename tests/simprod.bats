setup() {
    DIR="$( cd "$( dirname "$BATS_TEST_FILENAME" )" >/dev/null 2>&1 && pwd )"
    PATH="$DIR/../src:$PATH"
    load '../external/bats-support/load'
    load '../external/bats-assert/load'
}

# Without argument
# ----------------

@test "simprod sans argument réussit" {
    run ./simprod
    assert_success
}

@test "simprod sans argument affiche le nom du programme" {
    run ./simprod
    assert_line --partial "NAME"
    assert_line --partial "simprod"
}

@test "simprod sans argument affiche la syntaxe générale" {
    run ./simprod
    assert_line --partial "SYNOPSIS"
}

@test "simprod sans argument affiche une description" {
    run ./simprod
    assert_line --partial "DESCRIPTION"
}
