// Standalone decoder regression test:
// c++ -std=c++11 -Wall -Wextra -Werror -I esphome/components/lgap/climate tests/lgap_telemetry_test.cpp -o /tmp/lgap-test && /tmp/lgap-test
#include "lgap_telemetry.h"
#include <cassert>
#include <cmath>
using namespace esphome::lgap::telemetry;
int main() {
  assert(eev_position(0x20,3)==800); assert(eev_position(0xb0,4)==1200);
  assert(eev_position(0xff,0xff)==65535);
  assert(reported_target(0x83,0x45)==20.5f); assert(reported_target(3,0x46)==21.0f);
  assert(std::fabs(pipe_temperature(34)-67.57f)<.001f);
  assert(std::fabs(pipe_temperature(42)-60.43f)<.001f);
  assert(std::fabs(pipe_temperature(180)-2.35f)<.001f);
  assert(!pipe_supported(160)); assert(!pipe_supported(255));
  assert(pipe_temperature(160)==(192.0f-160)/3);
  assert(pipe_coverage(34,255)==1); assert(pipe_coverage(34,42)==2); assert(pipe_coverage(0,255)==0);
  assert(room_supported(125)); assert(!room_supported(122)); assert(std::fabs(room_temperature(125)-21.7318846f)<.001f);
  int count=0;for(int i=0;i<256;++i){assert(std::isfinite(pipe_temperature(i)));assert(std::isfinite(room_temperature(i))==room_supported(i));count+=pipe_supported(i);}
  assert(count==134);
  for(int i=34;i<159;++i)assert(pipe_temperature(i)>pipe_temperature(i+1));
}
