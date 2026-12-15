#include "WireLib/communication/protocols/serial_interface.hpp"

#include "usb_device.h"
#include "usbd_cdc_if.h"
#include "usbd_def.h"


using namespace status_utils;
using namespace string_formatter;


StatusCode SerialInterface::transmit_bytes(const std::vector<uint8_t>& bytes)
{
    // Copy the data to the buffer
    copy_to_write_buffer(bytes);

    // Transmit via USB FS
    uint8_t transmit_status = CDC_Transmit_FS(
        const_cast<uint8_t*>(m_write_buffer.data()), std::min(bytes.size(), m_write_buffer.capacity())
    );
    // USBD_OK
    // USBD_FAIL
    // USBD_BUSY

    // If OK return OK
    return transmit_status == USBD_OK ? StatusCode::OK : StatusCode::FAILED;

} // end of "transmit_bytes(const std::vector<uint8_t>&))"


StatusCode SerialInterface::print(std::string text)
{
    // Convert to byte vector
    std::vector<uint8_t> buffer(text.begin(), text.end());

    // Send the data over
    // Return true if trasmit was USBD_OK
    return transmit_bytes(buffer);

} // end of "print(std::string)"


StatusCode SerialInterface::print(double data, int decimals)
{
    // Convert data to string and send it over
    return print(to_string(data, decimals));

} // end of "print(double)"


StatusCode SerialInterface::println(std::string text)
{
    // Add carriage return and newline
    return print(text + "\r\n");

} // end of println(std::string)


StatusCode SerialInterface::println(double data, int decimals)
{
    // Convert data to string and send it over
    return println(to_string(data, decimals));
    
} // end of println(double, int)


StatusCode SerialInterface::print_header(std::string header, std::string text)
{
    return println(
        timestamped_header(header, text)
    );

} // end of "print_header(std::string, std::string)"


StatusCode SerialInterface::print_header(std::string header, double data, int decimals)
{
    return print_header(header, to_string(data, decimals));

} // end of "print_header(std::string, std::string, int)"


StatusCode SerialInterface::info(std::string text)
{
    return print_header("INFO", text);

} // end of "info(std::string)"


StatusCode SerialInterface::info(double data, int decimals)
{
    return info(to_string(data, decimals));

} // end of "info(double, int)"


StatusCode SerialInterface::debug(std::string text)
{
    return print_header("DEBUG", text);

} // end of "debug(std::string)"


StatusCode SerialInterface::debug(double data, int decimals)
{
    return debug(to_string(data, decimals));

} // end of "debug(double, int)"


StatusCode SerialInterface::error(std::string text)
{
    return print_header("ERROR", text);

} // end of "error(std::string)"


StatusCode SerialInterface::error(double data, int decimals)
{
    return error(to_string(data, decimals));

} // end of "error(double, int)"


// Implementation from https://community.st.com/stm32-mcus-embedded-software-32/how-to-detect-if-usb-connection-is-established-127806
void SerialInterface::update_connection_status(uint8_t* pbuf)
{
    uint8_t state = pbuf[2];

    if(state & 0x01)
        m_is_connected = true;
    else
        m_is_connected = false;

} // end of "update_connection_status(uint8_t*)"


bool SerialInterface::is_connected()
{
    return m_is_connected;

} // end of "is_connected()"


SerialInterface Serial = SerialInterface();