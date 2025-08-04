#pragma once
#include "credentials.h"

void notify(long long score, long long diff, string &input_name, string& solver) {
    string command = "curl -s -X POST ";
    command.append("-H 'Content-Type: application/json' ");
    command.append("-d '{\"chat_id\": ");
    command.append(CHAT_ID);
    command.append(", \"text\": \"");

    command.append("<b>Score: ");
    command.append(to_string(score));
    command.append(" (");
    command.append(to_string(diff));
    command.append(" UP)</b>\n");
    command.append(input_name);
    command.append("\n");
    command.append("<b>[");
    command.append(solver);
    command.append("]</b> solver\n");

    command.append("\", \"disable_notification\": true, \"parse_mode\":\"HTML\"}' ");
    command.append("https://api.telegram.org/bot");
    command.append(TG_TOKEN);
    command.append("/sendMessage > /dev/null");
    system(command.c_str());
}
