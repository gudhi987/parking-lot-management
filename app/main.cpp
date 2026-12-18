#include <iostream>
#include <string>
#include <memory>
#include <chrono>
#include <optional>
#include <exception>
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/generators.hpp>
#include <boost/uuid/random_generator.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/uuid/uuid_io.hpp>

using namespace std;
using namespace boost::uuids;
using TimePoint = std::chrono::system_clock::time_point;
namespace chrono = std::chrono;

int main() {
    cout << "Hello, World!" << endl;
    cout << ceil(static_cast<double>(22)/7) -1 << endl;

    uuid sessionId=boost::uuids::random_generator()();
    cout << "Generated session uuid: " << sessionId << endl;
    // cout << max(0, ceil(static_cast<double>(22)/7) -1) << endl;
    return 0;
}