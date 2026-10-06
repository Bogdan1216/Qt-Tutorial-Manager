#ifndef A6_7_BOGDAN1216_TUTORIAL_H
#define A6_7_BOGDAN1216_TUTORIAL_H
#include <string>
#include <iostream>

class Tutorial {
private:
    std::string title;
    std::string presenter;
    int durationMinutes;
    int durationSeconds;
    int likes;
    std::string link;

public:
    Tutorial();

    Tutorial(const std::string& title, const std::string& presenter,
             int durationMinutes, int durationSeconds,
             int likes, const std::string& link);

    std::string getTitle() const;
    std::string getPresenter() const;
    int getDurationMinutes() const;
    int getDurationSeconds() const;
    int getLikes() const;
    std::string getLink() const;

    void setTitle(const std::string& newTitle);
    void setPresenter(const std::string& newPresenter);
    void setDurationMinutes(int newMinutes);
    void setDurationSeconds(int newSeconds);
    void setLikes(int newLikes);
    void setLink(const std::string& newLink);

    /*
     * Checks if two tutorials are equal.
     * Input: other - Tutorial object.
     * Precondition: true.
     * Output: true if the tutorials have the same title and presenter, false otherwise.
     * Postcondition: current tutorial is not modified.
     */
    bool operator==(const Tutorial& other) const;

    /*
     * Creates a string representation of a tutorial.
     * Input: -
     * Precondition: true.
     * Output: string containing all tutorial data.
     * Postcondition: current tutorial is not modified.
     */
    std::string toString() const;

    /*
     * Writes a tutorial to an output stream.
     * Format: title|presenter|minutes|seconds|likes|link
     */
    friend std::ostream& operator<<(std::ostream& output, const Tutorial& tutorial);

    /*
     * Reads a tutorial from an input stream.
     * Format: title|presenter|minutes|seconds|likes|link
     */
    friend std::istream& operator>>(std::istream& input, Tutorial& tutorial);
};



#endif //A6_7_BOGDAN1216_TUTORIAL_H
