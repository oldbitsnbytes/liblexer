#pragma once

#include <sl/log.h>

class playground {
    class log m_log{"playground_logs"};

    rem::code start_log_thread();
    rem::code end_log_thread();

public:
    static rem::code run();
};
