#include<iostream>
#include <string>
using namespace std;

// Base class
class Question
{
protected:
    string questionText;

public:
    // pure virtual function
    virtual void display() = 0;
    virtual bool checkAnswer(int Answer) = 0;

    // setter & getter
    void setQuestionText(string q)
    {
        questionText = q;
    }

    string getQuestionText()
    {
        return questionText;
    }

    virtual ~Question() {}
};


// Mcq question 
// Derived class
class MCQQuestion : public Question
{
private:
    string options[4];
    int correctAnswer;

public:
    MCQQuestion(string q, string o1, string o2, string o3, string o4, int correct)
    {
        questionText = q;
        options[0] = o1;
        options[1] = o2;
        options[2] = o3;
        options[3] = o4;
        correctAnswer = correct;
    }

    void display() override
    {
        cout << "\n" << questionText << "\n";
        for (int i = 0; i < 4; i++)
        {
            cout << i + 1 << "." << options[i] << endl;
        }
    }

    bool checkAnswer(int Answer) override
    {
        return (Answer >= 1 && Answer <= 4 && Answer == correctAnswer);
    }

    // setter & getter
    void setcorrectAnswer(int correct)
    {
        correctAnswer = correct;
    }

    int getcorrectAnswer()
    {
        return correctAnswer;
    }

    ~MCQQuestion() {}
};

// Quiz class
class Quiz
{
private:
    MCQQuestion* questions[5];
    int score;

public:
    Quiz()
    {
        score = 0;

        questions[0] = new MCQQuestion("What is C++?",
            "Language", "Plan", "Animal", "Food", 1);

        questions[1] = new MCQQuestion("2 + 2 = ?",
            "3", "4", "5", "6", 2);

        questions[2] = new MCQQuestion("OOP stands for?",
            "Object Oriented Programming", "Only One", "Open Output", "None", 1);

        questions[3] = new MCQQuestion("Input in C++?",
            "cout", "cin", "print", "scan", 2);

        questions[4] = new MCQQuestion("End statement in C++?",
            ".", ",", ";", ":", 3);
    }

    // Result 
    void showResult()
    {
        string grade;
        string message;
        double percent = (score / 5.0) * 100;
        int wrong = 5 - score;

        if (percent >= 90)
        {
            grade = "A";
            message = "Excellent";
        }
        else if (percent >= 80)
        {
            grade = "B";
            message = "Very Good";
        }
        else if (percent >= 70)
        {
            grade = "C";
            message = "Good";
        }
        else if (percent >= 60)
        {
            grade = "D";
            message = "Needs Improvment";
        }
        else
        {
            grade = "F";
            message = "Failed...please try again!";
        }
        cout << "Correct Answers: " << score << endl;
        cout << "Wrong Answers: " << (5 - score) << endl;
        cout << "Percentage: " << percent << "%" << endl;
        cout << "Grade: " << grade << endl;
        cout << "Message: " << message << endl;

        if (score == 5)
        {
            cout << "Perfect Score!!!!";
        }
        else if (score >= 3)
        {
            cout << "Good Job";
        }
        else
        {
            cout << "Better Luck Next Time...";
        }
    }
    //start quiz
    void startQuiz()
    {
        score = 0;
        int answer;

        cout << "\n------Quiz starts-------\n";


        for (int i = 0; i < 5; i++)
        {
            questions[i]->display();
            cout << " Answer(1-4): ";
            cin >> answer;

            if (questions[i]->checkAnswer(answer))
            {
                cout << "\n Correct!\n";
                score++;
            }
            else
            {
                cout << "\n Wrong!\n";
            }
        }

        showResult();
    }
    ~Quiz()
    {
        for (int i = 0; i < 5; i++)
        {
            delete questions[i];
        }
    }
};

int main()
{
    Quiz q;
    int choice;

    while (true)
    {
        cout << "\n-----Menu------\n";
        cout << "1. Start Quiz\n";
        cout << "2. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            q.startQuiz();
        }
        else if (choice == 2) {
            cout << "Goodbye";
            break;
        }
        else
        {
            cout << "Invalid choice!\n";
        }
    }

    return 0;
}