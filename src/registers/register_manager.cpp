#include "WireLib/registers/register_manager.hpp"
#include "WireLib/communication/protocols/serial_interface.hpp"

// Initialize the static members
std::vector<uint8_t> RegisterManager::m_read_buffer;
std::vector<uint8_t> RegisterManager::m_write_buffer;
std::vector<uint8_t> RegisterManager::m_data_buffer;

std::unordered_map<uint8_t, RequestVariant> RegisterManager::m_request_map;
std::unordered_map<uint8_t, CommandVariant> RegisterManager::m_command_map;


status_utils::StatusCode RegisterManager::update(uint8_t reg, const std::vector<uint8_t>& incoming_data)
{
    // If both the maps are empty, return FAILED
    if(m_request_map.empty() && m_command_map.empty())
        return status_utils::StatusCode::FAILED;

    // Iterator from finding the request at the register
    auto request_it = m_request_map.find(reg);

    // If the register exists, call its runnable
    if(request_it != m_request_map.end())
    {
        // Get the bytes from the variant
        StatusedValue<vector<uint8_t>> request_call = std::visit(
            [](auto& request)
            {
                return request.get_bytes();
            },
            request_it->second // "second" is the request variant at the register (1st key, 2nd value)
        );

        // If something went wrong with the request
        // Don't write anything and return the status code
        if(!request_call.is_OK())
            return request_call.status;
        
        // This only executes when the request was OK
        set_write_buffer(request_call.value);

        return StatusCode::OK;
    }

    // Iterator from finding the command at the register
    auto command_it = m_command_map.find(reg);
    
    // If the register exists, call its runnable
    if(command_it != m_command_map.end())
    {    
        return std::visit(
            [&](auto& command) -> StatusCode
            {
                // If using acknowledgement, send back the data we received
                if(command.use_acknowledgement())
                    set_write_buffer(incoming_data);

                // decltype(command) is a macro to get the data type of `command`
                // std::decay_t will return the type without references, const, or volatile modifiers

                // This essentially gets the data type of `command`
                using DataType = typename std::decay_t<decltype(command)>::DataType;

                // Convert the incoming data into the one expected by the command
                DataType data = ByteConverter::from_bytes<DataType>(incoming_data);

                return command.run(data);
            },
            command_it->second // "second" is the command variant at the register (1st key, 2nd value)
        );
    }

    // I'm not sure how code would get here but if it does then das bad
    return status_utils::StatusCode::FAILED;

} // end of "update"


status_utils::StatusCode RegisterManager::update()
{
    // 0 - Register
    // 1 - Length
    // 2... - Data

    // Data starts at the 3rd element
    // So if the read buffer doesn't have any data, then return an error 
    if(m_read_buffer.size() <= 2)
        return status_utils::StatusCode::FAILED;

    // Get the register the packet is writing to and populate the data buffer
    uint8_t reg = extract_packet();

    // Call the corresponding callback to that register with the data payload
    return update(reg, m_data_buffer);

} // end of "update"


void RegisterManager::set_read_buffer(const std::vector<uint8_t>& data)
{
    m_read_buffer.assign(data.begin(), data.end());

} // end of "set_read_buffer(const std::vector<uint8_t>&)"


const std::vector<uint8_t>& RegisterManager::get_read_buffer()
{
    return m_read_buffer;

} // end of "get_read_buffer"


void RegisterManager::clear_read_buffer()
{
    m_read_buffer.clear();

} // end of "clear_read_buffer()"


void RegisterManager::set_write_buffer(const std::vector<uint8_t>& data)
{
    m_write_buffer.assign(data.begin(), data.end());

} // end of "set_read_buffer(const std::vector<uint8_t>&)"


std::vector<uint8_t>& RegisterManager::get_write_buffer()
{
    return m_write_buffer;

} // end of "get_write_buffer"


void RegisterManager::clear_write_buffer()
{
    m_write_buffer.clear();

} // end of "clear_write_buffer()"


uint8_t RegisterManager::extract_packet()
{
    // Copy the read data to another buffer but skip the first two bytes 
    // since it's the register and length of packet
    m_data_buffer.assign(m_read_buffer.begin() + 2, m_read_buffer.end());

    return m_read_buffer.at(0);

} // end of "extract_packet()"