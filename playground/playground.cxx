#include "playground.h"


#include <iostream>
#include <cmath>
#include <algorithm>
#include <iomanip>


rem::code playground::start_log_thread()
{
    m_log.open(std::ios_base::out|std::ios_base::trunc);
    log::info << rem::this_location() << log::eol;
    log::write << "Started logbook thread." << log::eol;
    return rem::Ready;
}

rem::code playground::end_log_thread()
{
    log::info << rem::this_location() << log::eol;
    m_log.stop(); // waits for  the log::file::run to gracefully terminates.
    return rem::Done;
}


rem::code playground::test_scan_number(std::string_view num_text)
{
    sl::lang::scanner scanner;
    scanner = num_text;
    auto _ = log::enter("Test scan numeric expression literal:");
    auto result = scanner.scan_num_expr();
    if (!result.first) {
        log::error << result.first << log::eol;
        auto id = scanner.scan_identifier();
        log::write << id.first << log::eol;
        if (!id.first) {
            log::write << id.first << log::eol;
            return id.first;
        }
        log::info << "scanned '" << id.second << "'"  << log::eol;
    }
    // number test is  valid:
    auto n = result.second;
    log::status <<  "scanned: [" << color::Yellow << n.value<float>() << color::R <<"]:" << sl::lang::component::type_name(n.value_type) << " -> "<< result.first  <<  ";" << log::eol;
   return rem::Ready;
}


rem::code playground::run()
{
    playground play;
    play.start_log_thread();
    auto _ = log::enter("Playground is set");
    log::message << "Starting log thread." << log::eol;
    //log::info << "check merge_css_xterm256(): " << merge_css_xterm256_rgb() << log::eol;
    log::info << "Create parent-child object:" << log::eol;
    auto* parent = new sl::object();
    auto* child = new sl::object(parent);
    std::cout << " Now testing scanner with 42.042" << std::endl;
    std::cerr << playground::test_scan_number("42.042") << std::endl;
    log::info << "Deleting parent object:" << log::eol;
    delete parent;
    play.end_log_thread();
    return rem::Success;
}


