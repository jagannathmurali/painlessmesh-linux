#ifdef PMESH_TESTING

#include "wifi_test.h"

namespace pm_linux::detail {
void mockSetScanFixture(int index);
}

namespace pm_linux::test {

void setScanFixture(ScanFixture fixture) {
  detail::mockSetScanFixture(static_cast<int>(fixture));
}

}  // namespace pm_linux::test

#endif  // PMESH_TESTING
