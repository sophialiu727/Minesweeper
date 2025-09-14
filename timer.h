//
// Created by sophi on 4/18/2025.
//
#ifndef TIMER_H
#define TIMER_H
#include <iostream>
#include <string>
#include <chrono>

using namespace std;

class timer {
    bool started = false;
    bool paused = false;
    bool ended = false;
    chrono::steady_clock::time_point  start_time;
    chrono::seconds elapsed_time{0};
public:
    //chrono::steady_clock::now(); is the current time from clock
    timer() : started(false), elapsed_time(0), start_time(chrono::steady_clock::now()) {}
    void start() {
        //if it's not started
        if (!started) {
            start_time = chrono::steady_clock::now();
            elapsed_time = chrono::seconds(0);
            started = true;
            paused = false;
        }
    }

    void pause() {
        //if it's not paused
        if (started && !paused) {
            elapsed_time += std::chrono::duration_cast<std::chrono::seconds>(chrono::steady_clock::now() - start_time);
            paused = true;
        }
    }

    void resume() {
        if (started && paused) {
            start_time = chrono::steady_clock::now();
            paused = false;
        }
    }

    void reset() {
        elapsed_time = chrono::seconds(0);
        started = false;
        paused = false;
        ended = false;
    }

    int get_elapsed_time() const {
        auto now = std::chrono::steady_clock::now();
        auto elapsed = elapsed_time;
        if (started && !ended && !paused) {
            elapsed += chrono::duration_cast<std::chrono::seconds>(now - start_time);
        }
        return elapsed.count();
    }

    bool isStarted() {
        return started;
    }

    bool isPaused() {
        return paused;
    }

    bool isEnded() {
        return ended;
    }

    void end() {
        if (started && !ended && !paused) {
            ended = true;
            elapsed_time += chrono::duration_cast<std::chrono::seconds>(chrono::steady_clock::now() - start_time);
        }
    }
};
#endif //TIMER_H

