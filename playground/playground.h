#include <sl/object.h>
#include <sl/scanner.h>
#include <sl/log.h>

class playground{
    class log m_log{"playground_logs"};

    rem::code start_log_thread();
    rem::code end_log_thread();
public:
    static rem::code run();
    static rem::code test_scan_number(std::string_view num_text);

    static size_t merge_css_xterm256();
};
