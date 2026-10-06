#include "Tutorial.h"
#include <sstream>
#include <vector>

Tutorial::Tutorial() {
    this->title = "";
    this->presenter = "";
    this->durationMinutes = 0;
    this->durationSeconds = 0;
    this->likes = 0;
    this->link = "";
}

Tutorial::Tutorial(const std::string& title, const std::string& presenter,
                   int durationMinutes, int durationSeconds,
                   int likes, const std::string& link) {
    this->title = title;
    this->presenter = presenter;
    this->durationMinutes = durationMinutes;
    this->durationSeconds = durationSeconds;
    this->likes = likes;
    this->link = link;
}

std::string Tutorial::getTitle() const {
    return this->title;
}

std::string Tutorial::getPresenter() const {
    return this->presenter;
}

int Tutorial::getDurationMinutes() const {
    return this->durationMinutes;
}

int Tutorial::getDurationSeconds() const {
    return this->durationSeconds;
}

int Tutorial::getLikes() const {
    return this->likes;
}

std::string Tutorial::getLink() const {
    return this->link;
}

void Tutorial::setTitle(const std::string& newTitle) {
    this->title = newTitle;
}

void Tutorial::setPresenter(const std::string& newPresenter) {
    this->presenter = newPresenter;
}

void Tutorial::setDurationMinutes(int newMinutes) {
    this->durationMinutes = newMinutes;
}

void Tutorial::setDurationSeconds(int newSeconds) {
    this->durationSeconds = newSeconds;
}

void Tutorial::setLikes(int newLikes) {
    this->likes = newLikes;
}

void Tutorial::setLink(const std::string& newLink) {
    this->link = newLink;
}

bool Tutorial::operator==(const Tutorial& other) const {
    return this->title == other.title && this->presenter == other.presenter;
}

std::string Tutorial::toString() const {
    return "Title: " + this->title +
           " | Presenter: " + this->presenter +
           " | Duration: " + std::to_string(this->durationMinutes) + " min " +
           std::to_string(this->durationSeconds) + " sec" +
           " | Likes: " + std::to_string(this->likes) +
           " | Link: " + this->link;
}

std::ostream& operator<<(std::ostream& output, const Tutorial& tutorial) {
    output << tutorial.title << "|"
           << tutorial.presenter << "|"
           << tutorial.durationMinutes << "|"
           << tutorial.durationSeconds << "|"
           << tutorial.likes << "|"
           << tutorial.link;

    return output;
}

std::istream& operator>>(std::istream& input, Tutorial& tutorial) {
    std::string line;
    std::getline(input, line);

    if (line.empty()) {
        input.setstate(std::ios::failbit);
        return input;
    }

    std::stringstream stream(line);
    std::vector<std::string> tokens;
    std::string token;

    while (std::getline(stream, token, '|')) {
        tokens.push_back(token);
    }

    if (tokens.size() != 6) {
        input.setstate(std::ios::failbit);
        return input;
    }

    tutorial.title = tokens[0];
    tutorial.presenter = tokens[1];
    tutorial.durationMinutes = std::stoi(tokens[2]);
    tutorial.durationSeconds = std::stoi(tokens[3]);
    tutorial.likes = std::stoi(tokens[4]);
    tutorial.link = tokens[5];

    return input;
}