#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <random>
#include <tgbot/tgbot.h>

using namespace std;
using namespace TgBot;

map <long long, string> entr;

string chtos(string* a, int size){

    string res = "";

    for(int i = 0; i < size; i++){
        res += a[i];
    }

    return res;
}

void randomizing(string& rand){

    rand = "";

    random_device dev;
    mt19937 rng(dev());
    uniform_int_distribution<std::mt19937::result_type> dist6(0,9);

    for(int i = 0; i < 4; i++){
        rand += to_string(dist6(rng));
    }

}


int main(){

    Bot bot("7709351837:AAHDyqMe8mh00wC5rNpBHpG2UEMiyaHMf1U");

    InlineKeyboardMarkup::Ptr keyboard_one(new InlineKeyboardMarkup());
    vector<InlineKeyboardButton::Ptr> rw0;
    InlineKeyboardButton::Ptr checkButton(new InlineKeyboardButton);
    checkButton->text = "Game";
    checkButton->callbackData = "game_query";

    rw0.push_back(checkButton);
    keyboard_one->inlineKeyboard.push_back(rw0);

    bot.getEvents().onCallbackQuery([&](CallbackQuery::Ptr query){
        if(query->data == "game_query"){
            bot.getApi().sendMessage(query->message->chat->id, "Я загадал число, попробуй отгадать его!");
            randomizing(entr[query->message->chat->id]);
        }
    });

    bot.getEvents().onAnyMessage([&bot, &keyboard_one](Message::Ptr message){

        if(message->text == "/start"){

            bot.getApi().sendMessage(message->chat->id, "Привет, ты попал в игрового бота, нажми на кнопочку, чтобы я загадал 4-х значное число и ты попытался его отгадать", nullptr, nullptr, keyboard_one);
            
            entr[message->chat->id] = "";

        } else{

            cout << message->chat->id << ": " << entr[message->chat->id] << " | " << message->text << endl;
        
            string callBack[4] = {"🔴", "🔴", "🔴", "🔴"};

            string user_ans = message->text;

            for(int i = 0; i < 4; i++){

                if(entr[message->chat->id].find(user_ans[i]) != string::npos) callBack[i] = "🟡";

            }

            for(int i = 0; i < 4; i++){

                if(entr[message->chat->id][i] == user_ans[i]){
                    callBack[i] = "🟢";
                }

            }

            bot.getApi().sendMessage(message->chat->id, chtos(callBack, size(callBack)));

            if(callBack[0] == "🟢" && callBack[1] == "🟢" && callBack[2] == "🟢" && callBack[3] == "🟢"){
                bot.getApi().sendMessage(message->chat->id, "Поздравляю, ты победил!", nullptr, nullptr, keyboard_one);
            }

        }

    });

    TgLongPoll longPoll(bot);

    int count = 0;

    while(true){
        if(count == 0){
            cout << "Long poll started\n";
            count = 1000;
        }
        longPoll.start();
        count--;
    }
    
    return 0;
}