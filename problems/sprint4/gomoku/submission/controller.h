#pragma once

#ifdef PRAC_TESTS
#include "../tests/model.h"
#include "../tests/view.h"
#else
#include "model.h"
#include "view.h"
#endif

class Controller {
public:

    Controller() {
        auto new_game_cb = [&](size_t x, size_t y){
            model_.Reset(x, y);
            view_.SetupField(x, y);
            UpdateStatus();
        };

        auto move_cb = [&](size_t x, size_t y){
            Symbol symbol = model_.DoMove(x ,y);
            if(symbol!=Symbol::kEmpty){
                view_.UpdateCell(x,y,ToQString(symbol));
            }
            UpdateStatus();
        };

        view_.SetNewgameCallback(new_game_cb);
        view_.SetMoveCallback(move_cb);

        new_game_cb(3,3);

        view_.show();
    }

private:
    void UpdateStatus(){
        if(model_.GetWinner() == std::nullopt){
            Symbol next_player = model_.GetNextPlayer();
            view_.SetStatus("Ход игрока " + ToQString(next_player));
            view_.SetStatusStyle("black", false);
        }
        else if(model_.GetWinner() == Symbol::kEmpty){
            view_.SetStatus("Ничья");
            view_.SetStatusStyle("red", true);
        }
        else{
            view_.SetStatus("Выиграл " + ToQString(*model_.GetWinner()));
            view_.SetStatusStyle("green", true);
            std::vector<std::pair<size_t, size_t>> vec = model_.GetWinnerPath();
            for(auto cell : vec){
                view_.SetCellStyle(cell.first, cell.second, "green", true);
            }
        }
    }
    Model model_;
    View view_;
};
