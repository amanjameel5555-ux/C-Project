#include <iostream>
#include <iomanip>
#include <ctime>
#include <cstdlib>
using namespace std;

#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define YELLOW "\033[1;33m"
#define CYAN "\033[1;36m"
#define MAGENTA "\033[1;35m"
#define RESET "\033[0m"

void showTitle()
{
    cout << setw(45) << CYAN
         << "---------- NUMBER GUESSING GAME ----------"
         << RESET << endl;
}
long long chooseLives()
{
    int choice;
    long long lives;

    cout << YELLOW << "\nChoose Lives Option\n";
    cout << "1. 7 Lives\n";
    cout << "2. Infinite Lives\n";
    cout << "3. Choose Number Of Lives\n" << RESET;
    cout << CYAN << "Select Option: " << RESET;
    cin >> choice;
	 if (choice == 1) return 7;
    else if (choice == 2) return -1;
    else
    {
        cout << MAGENTA << "Enter Number Of Lives: " << RESET;
        cin >> lives;
        return lives;
    }
}
long long generateRandom()
{
    return rand() % 10000; 
}
bool checkGuess(long long guess, long long secret)
{
    if (guess == secret)
    {
        cout << GREEN << "\n🎉 Congratulations! You guessed the correct number!"
             << RESET << endl;
        return true;
    }
    else if (guess > secret)
        cout << RED << "Your guess is higher than the secret number." << RESET << endl;
    else
        cout << YELLOW << "Your guess is lower than the secret number." << RESET << endl;

    return false;
}
int digitMatchPercent(long long guess, long long secret)
{
    string g = to_string(guess);
    string s = to_string(secret);

    int len = min(g.length(), s.length());
    int match = 0;

    for (int i = 0; i < len; i++)
    {
        if (g[i] == s[i])
            match++;
        else
            break;
    }
    if (match >= 4) return 100;
    else if (match == 3) return 75;
    else if (match == 2) return 50;
    else if (match == 1) return 25;
    else return 0;
}
int main()
{
    srand(time(0));
    int mode, again;
    long long lives, secret, guess;

start:
    system("cls");
    showTitle();

    cout << MAGENTA << "\n1. You are playing with the computer\n";
    cout << "2. You are playing with the Friend\n" << RESET;
    cout << CYAN << "Select Mode: " << RESET;
    cin >> mode;

    lives = chooseLives();
    system("cls");

    if (mode == 1)
    {
        secret = generateRandom();
        cout << CYAN << "Computer has chosen a 4-digit number!" << RESET << endl;
    }
    else
    {
        cout << "Friend, enter secret number: ";
        cin >> secret;
        system("cls");
        cout << MAGENTA << "Start Guessing!" << RESET << endl;
    }

game:
    cout << GREEN << "\nEnter Your Guess: " << RESET;
    cin >> guess;

    if (checkGuess(guess, secret))
        goto end;

    cout << MAGENTA << "Digit Match Percentage: "
         << digitMatchPercent(guess, secret) << "%" << RESET << endl;

    if (lives != -1)
    {
        lives--;
        cout << CYAN << "Lives Left: " << lives << RESET << endl;

        if (lives == 0)
        {
            cout << RED << "\nGame Over!" << RESET << endl;
			cout<<MAGENTA<<"\t\t\tDo not worry! You could not guess the number this time. Try again"<<RESET<<endl;
			cout<<YELLOW<<"The number you were trying to guess was: "<<RESET<<RED<<secret<<RESET<<endl;
            goto end;
        }
    }
    goto game;

end:
    cout << CYAN << "\nPress 1 to Play Again\n Any other key to Exit: " << RESET;
    cin >> again;
    if (again == 1)
        goto start;
    cout << MAGENTA << "\nThank you for playing! We hope you enjoyed the game. " << RESET << endl;
    return 0;
}