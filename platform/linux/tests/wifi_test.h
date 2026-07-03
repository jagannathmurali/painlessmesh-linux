#ifdef PMESH_TESTING

#ifndef _WIFI_TEST_H_
#define _WIFI_TEST_H_

namespace pm_linux::test {

enum class ScanFixture {
  Success = 0,
  Empty = 1,
  Failure = 2
};

void setScanFixture(ScanFixture fixture);

}  // namespace pm_linux::test

#endif  // _WIFI_TEST_H_

#endif  // PMESH_TESTING
