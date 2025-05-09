#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Player {
public:
    string name;
    int totalScore;

    Player() {
        name = "";
        totalScore = 0;
    }

    Player(const string& n, int score) {
        name = n;
        totalScore = score;
    }
};

class Leaderboard {
private:
    Player* heap[10];
    int size;
    const string filename = "scores.txt";  // Default filename for loading and saving

    void swap(Player*& a, Player*& b) {
        Player* temp = a;
        a = b;
        b = temp;
    }

    void heapifyDown(int i) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;

        if (left < size && heap[left]->totalScore < heap[smallest]->totalScore)
            smallest = left;
        if (right < size && heap[right]->totalScore < heap[smallest]->totalScore)
            smallest = right;

        if (smallest != i) {
            swap(heap[i], heap[smallest]);
            heapifyDown(smallest);
        }
    }

    void heapifyUp(int i) {
        int parent = (i - 1) / 2;
        if (i > 0 && heap[i]->totalScore < heap[parent]->totalScore) {
            swap(heap[i], heap[parent]);
            heapifyUp(parent);
        }
    }

public:
    Leaderboard() {
        size = 0;
        for (int i = 0; i < 10; ++i)
            heap[i] = nullptr;
        loadFromFile();  // Automatically load from file upon initialization
    }

    void updateScore(const string& name, int newScore) {
        cout << "Scores being added " << name << endl;
        for (int i = 0; i < size; ++i) {
            if (heap[i]->name == name) {
                heap[i]->totalScore += newScore;
                heapifyDown(i);
                heapifyUp(i);
                saveToFile();  // Save the updated leaderboard
                return;
            }
        }

        // If player doesn't exist, add to heap
        Player* newPlayer = new Player(name, newScore);

        if (size < 10) {
            heap[size] = newPlayer;
            heapifyUp(size);
            size++;
        }
        else if (newPlayer->totalScore > heap[0]->totalScore) {
            delete heap[0];
            heap[0] = newPlayer;
            heapifyDown(0);
        }
        else {
            delete newPlayer; // too low to be in top 10
        }

        saveToFile();  // Save the updated leaderboard
    }

    void loadFromFile() {
        ifstream file(filename);
        if (!file.is_open()) return;

        string name;
        int score;
        while (file >> name >> score) {
            updateScore(name, score);  // Updates the leaderboard with each line in file
        }

        file.close();
    }

    void saveToFile() {
        ofstream file(filename);
        if (!file.is_open()) return;

        Player* temp[10];
        for (int i = 0; i < size; ++i) temp[i] = heap[i];

        // Sorting leaderboard by score in descending order for saving
        for (int i = 0; i < size - 1; ++i)
            for (int j = i + 1; j < size; ++j)
                if (temp[i]->totalScore < temp[j]->totalScore)
                    swap(temp[i], temp[j]);

        for (int i = 0; i < size; ++i)
            file << temp[i]->name << " " << temp[i]->totalScore << endl;

        file.close();
    }

    void draw(RenderWindow& window) {
        Font font;
        font.loadFromFile("images/Sansation.ttf");
        Player* temp[10];
        for (int i = 0; i < size; ++i) temp[i] = heap[i];

        
        for (int i = 0; i < size - 1; ++i)
            for (int j = i + 1; j < size; ++j)
                if (temp[i]->totalScore < temp[j]->totalScore)
                    swap(temp[i], temp[j]);

        for (int i = 0; i < size; ++i) {
            sf::Text text;
            text.setFont(font);
            text.setCharacterSize(24);
            text.setFillColor(sf::Color::White);
            text.setString(to_string(i + 1) + ". " + temp[i]->name + " - " + to_string(temp[i]->totalScore));
            text.setPosition(50, 50 + i * 40);
            window.draw(text);
        }
    }
};
