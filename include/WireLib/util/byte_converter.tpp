#include "WireLib/util/byte_converter.hpp"


using namespace std;


template <typename T>
T ByteConverter::from_bytes(const vector<uint8_t>& v_bytes)
{
    // Check if v_bytes has the same bytes needed to convert T
    if(v_bytes.size() != sizeof(T))
        return T();

    T value;

    memcpy(&value, v_bytes.data(), sizeof(T));

    return value;
        
} // end of "from_bytes(const vector<uint8_t>&)"


template <typename T>
vector<uint8_t> ByteConverter::to_bytes(T value)
{
    vector<uint8_t> bytes(sizeof(T));

    memcpy(bytes.data(), &value, sizeof(T));

    // Return the vector
    return bytes;

} // end of "to_bytes(T)"