import pytest                                                     # for the markers below
from pytest_embedded import Dut                                   # Dut = "device under test": here, QEMU running your firmware

@pytest.mark.qemu                                                 # this test runs in QEMU, not on a board
@pytest.mark.parametrize('target', ['esp32'], indirect=True)      # which chip: needed when the idf-ci plugin is installed                         # Dut = "device under test": here, QEMU running your firmware

def test_zb_logic_in_qemu(dut: Dut) -> None:                      # pytest runs every function named test_*
    dut.expect_exact('ZB_TESTS_START', timeout=30)                # wait for the firmware's start marker
    m = dut.expect(r'(\d+) Tests (\d+) Failures (\d+) Ignored', timeout=30)   # wait for Unity's summary line
    tests, failures, ignored = (int(x) for x in m.groups())      # pull the three numbers out of it
    dut.expect_exact('ZB_TESTS_DONE', timeout=10)                 # firmware finished normally
    assert tests == 9, f'expected 9 tests, firmware ran {tests}'  # catches skipped or deleted tests
    assert failures == 0, f'{failures} unit test(s) failed in QEMU'   # catches failing tests

