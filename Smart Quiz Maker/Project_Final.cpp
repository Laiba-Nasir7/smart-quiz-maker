#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

void setColor(int color) //Change color in console
{
  SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

const int RESET = 7;
const int RED = 12;
const int GREEN = 10;
const int YELLOW = 14;
const int CYAN = 11;
const int MAGENTA = 13;
const int BLUE = 9;
const int WHITE = 15;

struct Users {
  string id;
  string name;
  string role;
  string password;
  string contact;     
  string designation; 
};
struct Question {
  string q;
  string a;
  string b;
  string c;
  string d;
  char correct;

};
struct Quiz {
  string quiz_id;
  string title;
  string description; 
  string subject;
  int total;
  int timer;
  Question *ques;//Dynamic memory allocation 
};
struct Result {
  string student_id;
  string quiz_id;
  int score;
  char grade;
  int total;
};
char assigngrade(int score, int total) //will calculate grade
{
  double per = (score * 100.0) / total;
  if (per >= 90)
    return 'A';
  if (per >= 80)
    return 'B';
  if (per >= 70)
    return 'C';
  if (per >= 60)
    return 'D';
  else
    return 'F';
}
string login(Users *user, int user_count,
             string role) // Handling user login and returns ID
{
  string password, id;
  setColor(YELLOW);
  cout << "Enter ID: ";
  setColor(RESET);
  cin >> id;
  setColor(YELLOW);
  cout << "Enter Password: ";
  setColor(RESET);
  cin >> password;

  for (int i = 0; i < user_count; i++) {
    if (user[i].id == id && user[i].password == password &&
        user[i].role == role) {
      return id;
    }
  }
  return "";
}
int loadusers(Users *&users) // Loads user's data from file
{
  ifstream f("users.txt");
  int count = 0;
  users = new Users[100];
  // Updated to read contact and designation
  while (f >> users[count].id >> users[count].name >> users[count].password >>
         users[count].role >> users[count].contact >> users[count].designation)
    count++;
  f.close();
  return count;
}
void saveuser(Users *users, int count) // Saves user's data to file
{
  ofstream f("users.txt");
  for (int i = 0; i < count; i++) {
    // Updated to write contact and designation
    f << users[i].id << " " << users[i].name << " " << users[i].password << " "
      << users[i].role << " " << users[i].contact << " " << users[i].designation
      << endl;
  }
  f.close();
}
int loadquiz(Quiz *&quizzes) // Loads quiz data from file
{
  ifstream f("quiz.txt");
  int count = 0;
  quizzes = new Quiz[100];
  while (f >> quizzes[count].quiz_id >> quizzes[count].title >>
         quizzes[count].description >> quizzes[count].subject >>
         quizzes[count].total >> quizzes[count].timer) {
    quizzes[count].ques = new Question[quizzes[count].total];
    f.ignore();
    for (int i = 0; i < quizzes[count].total; i++) {
      getline(f, quizzes[count].ques[i].q);
      getline(f, quizzes[count].ques[i].a);
      getline(f, quizzes[count].ques[i].b);
      getline(f, quizzes[count].ques[i].c);
      getline(f, quizzes[count].ques[i].d);
      f >> quizzes[count].ques[i].correct;
      f.ignore();
    }
    count++;
  }
  f.close();
  return count;
}
void savequiz(Quiz *quizzes, int count) // Saves quiz data to file
{
  // Creates backup before saving
  remove("quiz_backup.txt");
  rename("quiz.txt", "quiz_backup.txt");

  ofstream f("quiz.txt");
  for (int i = 0; i < count; i++) {
    f << quizzes[i].quiz_id << " " << quizzes[i].title << " "
      << quizzes[i].description << " " << quizzes[i].subject << " "
      << quizzes[i].total << " " << quizzes[i].timer << endl;
    for (int j = 0; j < quizzes[i].total; j++) {
      f << quizzes[i].ques[j].q << endl;
      f << quizzes[i].ques[j].a << endl;
      f << quizzes[i].ques[j].b << endl;
      f << quizzes[i].ques[j].c << endl;
      f << quizzes[i].ques[j].d << endl;
      f << quizzes[i].ques[j].correct << endl;
    }
  }

  f.close();
}
int loadresult(Result *&result) // Loads result data from file
{
  ifstream f("result.txt");
  int count = 0;
  result = new Result[500];
  while (f >> result[count].student_id >> result[count].quiz_id >>
         result[count].score >> result[count].grade) {
    count++;
  }
  f.close();
  return count;
}
void saveresult(Result *result, int count) // Saves result data to file
{
  ofstream f("result.txt");
  for (int i = 0; i < count; i++) {
    f << result[i].student_id << " " << result[i].quiz_id << " "
      << result[i].score << " " << result[i].grade << endl;
  }
  f.close();
}
void teacherdashboard(Users *&user, int user_count, Quiz *&quizzes,
                      int &quiz_count, Result *result, int result_count,
                      string teacherID);

void admindashboard(Users *&user, int &user_count, Quiz *&quizzes,
                    int &quiz_count, Result *result,
                    int result_count) //Menu and features of admin
{
  int choice;
  do {
    setColor(BLUE);
    cout << "\nAdmin's Dashboard" << endl;
    setColor(RESET);
    cout << "1. Login as Teacher" << endl;
    cout << "2. Update User" << endl;
    cout << "3. Add User" << endl;
    cout << "4. Remove User" << endl;
    cout << "5. Search User" << endl;
    cout << "6. View Users" << endl;
    cout << "7. Logout" << endl;
    setColor(YELLOW);
    cout << "Enter Choice: ";
    setColor(RESET);
    if (!(cin >> choice)) {
      cin.clear();//Give chances until user enters correct one
      cin.ignore(1000, '\n');
      choice = 0;
    } else {
      cin.ignore(1000, '\n');
    }

    if (choice == 1) { // Login as Teacher
      string tid;
      setColor(YELLOW);
      cout << "Enter Teacher ID to Login as: ";
      setColor(RESET);
      cin >> tid;

      // Verifies teacher's exists
      bool exists = false;
      for (int i = 0; i < user_count; i++) {
        if (user[i].id == tid && user[i].role == "teacher") {
          exists = true;
          break;
        }
      }

      if (exists) {
        teacherdashboard(user, user_count, quizzes, quiz_count, result,
                         result_count, tid);
      } else {
        setColor(RED);
        cout << "Teacher ID not found!" << endl;
        setColor(RESET);
      }
    }
    if (choice == 2) { // For updating user
      string id;
      setColor(YELLOW);
      cout << "Enter ID to update: ";
      setColor(RESET);
      cin >> id;
      bool found = false;
      for (int i = 0; i < user_count; i++) {
        if (user[i].id == id) {
          setColor(YELLOW);
          cout << "Enter new ID: ";
          setColor(RESET);
          cin >> user[i].id;

          setColor(YELLOW);
          cout << "Enter new name: ";
          setColor(RESET);
          cin >> user[i].name;
          setColor(YELLOW);
          cout << "Enter new password: ";
          setColor(RESET);
          cin >> user[i].password;
          setColor(YELLOW);
          cout << "Enter new role: ";
          setColor(RESET);
          cin >> user[i].role;

          setColor(YELLOW);
          cout << "Enter new contact: ";
          setColor(RESET);
          cin >> user[i].contact;
          setColor(YELLOW);
          cout << "Enter new designation: ";
          setColor(RESET);
          cin >> user[i].designation;

          saveuser(user, user_count);
          found = true;
          break;
        }
      }
      if (found == false) {
        setColor(RED);
        cout << "User not found!" << endl;
        setColor(RESET);
      } else {
        setColor(GREEN);
        cout << "User updated successfully!" << endl;
        setColor(RESET);
      }
    }
    if (choice == 3) { // For adding user
      string name, password, id, role, contact, designation;
      setColor(YELLOW);
      cout << "Name: ";
      setColor(RESET);
      cin >> name;
      setColor(YELLOW);
      cout << "Password: ";
      setColor(RESET);
      cin >> password;
      setColor(YELLOW);
      cout << "Role (admin/teacher/student): ";
      setColor(RESET);
      cin >> role;
      setColor(YELLOW);
      cout << "ID: ";
      setColor(RESET);
      cin >> id;
      setColor(YELLOW);
      cout << "Contact: ";
      setColor(RESET);
      cin >> contact;
      setColor(YELLOW);
      cout << "Designation: ";
      setColor(RESET);
      cin >> designation;

      user[user_count].id = id;
      user[user_count].password = password;
      user[user_count].name = name;
      user[user_count].role = role;
      user[user_count].contact = contact;
      user[user_count].designation = designation;
      user_count++;
      saveuser(user, user_count);
      setColor(GREEN);
      cout << "User added successfully!" << endl;
      setColor(RESET);
    }
    if (choice == 4) { // Removing User
      bool found = false;
      string name, id, role;
      setColor(YELLOW);
      cout << "Enter ID to Remove: ";
      setColor(RESET);
      cin >> id;

      for (int i = 0; i < user_count; i++) {
        if (user[i].id == id) {
          for (int j = i; j < user_count - 1; j++) {
            user[j] = user[j + 1];
          }
          user_count--;
          saveuser(user, user_count);
          found = true;
          break;
        }
      }
      if (found) {
        setColor(GREEN);
        cout << "User removed successfully!" << endl;
        setColor(RESET);
      } else {
        setColor(RED);
        cout << "User not found!" << endl;
        setColor(RESET);
      }
    }
    if (choice == 5) { // Search User
      string search;
      setColor(YELLOW);
      cout << "Enter Name or ID to search: ";
      setColor(RESET);
      cin >> search;
      bool found = false;
      setColor(CYAN);
      cout << "Search Results:" << endl;
      cout << left << setw(10) << "ID" << setw(15) << "Name" << setw(10)
           << "Role" << setw(15) << "Contact" << setw(15) << "Designation"
           << endl;
      cout << string(80, '-') << endl;
      setColor(RESET);
      for (int i = 0; i < user_count; i++) {
        if (user[i].id == search || user[i].name == search) {
          cout << left << setw(10) << user[i].id << setw(15) << user[i].name
               << setw(10) << user[i].role << setw(15) << user[i].contact
               << setw(15) << user[i].designation << endl;
          found = true;
        }
      }
      if (!found) {
        setColor(RED);
        cout << "No user found!" << endl;
        setColor(RESET);
      }
    }
    if (choice == 6) { // View Users
      setColor(CYAN);
      cout << "\nUsers List:" << endl;
      cout << left << setw(10) << "ID" << setw(15) << "Name" << setw(10)
           << "Role" << setw(15) << "Contact" << setw(15) << "Designation"
           << endl;
      cout << string(80, '-') << endl;
      setColor(RESET);
      for (int i = 0; i < user_count; i++) {
        cout << left << setw(10) << user[i].id << setw(15) << user[i].name
             << setw(10) << user[i].role << setw(15) << user[i].contact
             << setw(15) << user[i].designation << endl;
      }
    }
    if (choice == 7) {
      setColor(WHITE);
      cout << "Exiting Admin Dashboard..." << endl;
      setColor(RESET);
    }
  } while (choice != 7);
}
// Helper Forward Declarations
void saveAssignment(string quiz_id, string class_name);//Function prototype
bool checkAssignment(string quiz_id, string student_class);//Function prototype
string formatDisplay(string s);//Function prototype

void teacherdashboard(Users *&user, int user_count, Quiz *&quizzes,
                      int &quiz_count, Result *result, int result_count,
                      string teacherID) // Menu and features of teacher
{
  int choice;
  do {
    setColor(BLUE);
    cout << "\nTeacher's Dashboard" << endl;
    setColor(RESET);
    cout << "1. Update Profile" << endl;
    cout << "2. Create Quiz" << endl;
    cout << "3. Edit Quiz" << endl;
    cout << "4. Assign Quiz to Class" << endl;
    cout << "5. Results and Grading" << endl;
    cout << "6. Logout" << endl;
    setColor(YELLOW);
    cout << "Enter Choice: ";
    setColor(RESET);
    if (!(cin >> choice)) {
      cin.clear();//Give more chance if user enters wrong choice
      cin.ignore(1000, '\n');
      choice = 0;
    } else {
      cin.ignore(1000, '\n');//Ignore the new line and characters
    }

    if (choice == 1) { // Update Profile
      for (int i = 0; i < user_count; i++) {
        if (user[i].id == teacherID) {
          setColor(YELLOW);
          cout << "Enter new name (current: " << user[i].name << "): ";
          setColor(RESET);
          string newName;
          getline(cin, newName);
          if (!newName.empty())
            user[i].name = newName;

          setColor(YELLOW);
          cout << "Enter new password (current: " << user[i].password << "): ";
          setColor(RESET);
          string newPass;
          getline(cin, newPass);
          if (!newPass.empty())
            user[i].password = newPass;

          setColor(YELLOW);
          cout << "Enter new contact (current: " << user[i].contact << "): ";
          setColor(RESET);
          string newContact;
          getline(cin, newContact);
          if (!newContact.empty())
            user[i].contact = newContact;

          saveuser(user, user_count);
          setColor(GREEN);
          cout << "Profile updated successfully!" << endl;
          setColor(RESET);
          break;
        }
      }
    }

    if (choice == 2) { // Create Quiz
      string q_id, q_title, q_desc, q_sub;
      int total_q, timer_mins;
      setColor(YELLOW);
      cout << "Enter Quiz ID: ";
      setColor(RESET);
      cin >> q_id;
      // Check for unique ID
      bool unique = true;
      for (int i = 0; i < quiz_count; i++) {
        if (quizzes[i].quiz_id == q_id) {
          unique = false;
          break;
        }
      }
      if (!unique) {
        setColor(RED);
        cout << "Quiz ID must be unique!" << endl;
        setColor(RESET);
        continue;
      }

      setColor(YELLOW);
      setColor(YELLOW);
      cout << "Enter Quiz Title (Spaces will be replaced by '_'): ";
      setColor(RESET);
      cin.ignore();
      getline(cin, q_title);
      replace(q_title.begin(), q_title.end(), ' ', '_');

      setColor(YELLOW);
      cout << "Enter Quiz Description: ";
      setColor(RESET);
      getline(cin, q_desc);
      replace(q_desc.begin(), q_desc.end(), ' ', '_');

      setColor(YELLOW);
      cout << "Enter Subject: ";
      setColor(RESET);
      getline(cin, q_sub);
      replace(q_sub.begin(), q_sub.end(), ' ', '_');
      cout << "Enter Total Questions: ";
      cin >> total_q;
      cout << "Enter Timer (min): ";
      cin >> timer_mins;

      quizzes[quiz_count].quiz_id = q_id;
      quizzes[quiz_count].title = q_title;
      quizzes[quiz_count].description = q_desc;
      quizzes[quiz_count].subject = q_sub;
      quizzes[quiz_count].total = total_q;
      quizzes[quiz_count].timer = timer_mins;
      quizzes[quiz_count].ques = new Question[total_q];

      cin.ignore();
      for (int i = 0; i < total_q; i++) {
        setColor(BLUE);
        cout << "\nQuestion " << i + 1 << ":" << endl;
        setColor(RESET);
        cout << "Enter Question Text: ";
        getline(cin, quizzes[quiz_count].ques[i].q);

        cout << "Is this a True/False question? (y/n): ";
        char isTF;
        cin >> isTF;
        cin.ignore();

        if (tolower(isTF) == 'y') {
          quizzes[quiz_count].ques[i].a = "True";
          quizzes[quiz_count].ques[i].b = "False";
          quizzes[quiz_count].ques[i].c = "-";
          quizzes[quiz_count].ques[i].d = "-";
          cout << "Enter Correct Option (A for True, B for False): ";
          cin >> quizzes[quiz_count].ques[i].correct;
          cin.ignore();
        } else {
          cout << "Enter Option A: ";
          getline(cin, quizzes[quiz_count].ques[i].a);
          cout << "Enter Option B: ";
          getline(cin, quizzes[quiz_count].ques[i].b);
          cout << "Enter Option C: ";
          getline(cin, quizzes[quiz_count].ques[i].c);
          cout << "Enter Option D: ";
          getline(cin, quizzes[quiz_count].ques[i].d);
          cout << "Enter Correct Option (A/B/C/D): ";
          cin >> quizzes[quiz_count].ques[i].correct;
          cin.ignore();
        }
      }
      quiz_count++;

      // For previewing option
      cout << "\nPreview this quiz? (y/n): ";
      char doPreview;
      cin >> doPreview;
      if (tolower(doPreview) == 'y') {
        setColor(CYAN);
        cout << "\nPreviewing Quiz: " << quizzes[quiz_count - 1].title << endl;
        cout << "Description: " << quizzes[quiz_count - 1].description << endl;
        cout << "Subject: " << quizzes[quiz_count - 1].subject << endl;
        cout << "Time: " << quizzes[quiz_count - 1].timer << " mins" << endl;
        cout << "Total Questions: " << quizzes[quiz_count - 1].total << endl;
        cout << string(40, '-') << endl;
        setColor(RESET);

        for (int j = 0; j < quizzes[quiz_count - 1].total; j++) {
          setColor(YELLOW);
          cout << "Q" << j + 1 << ": " << quizzes[quiz_count - 1].ques[j].q
               << endl;
          setColor(RESET);
          cout << "A. " << quizzes[quiz_count - 1].ques[j].a << endl;
          cout << "B. " << quizzes[quiz_count - 1].ques[j].b << endl;
          cout << "C. " << quizzes[quiz_count - 1].ques[j].c << endl;
          cout << "D. " << quizzes[quiz_count - 1].ques[j].d << endl;
          setColor(GREEN);
          cout << "Correct Answer: " << quizzes[quiz_count - 1].ques[j].correct
               << endl;
          setColor(RESET);
          cout << endl;
        }
      }

      // For saving option
      cout << "Save this quiz? (y/n): ";
      char doSave;
      cin >> doSave;
      if (tolower(doSave) == 'y') {
        savequiz(quizzes, quiz_count);
        setColor(GREEN);
        cout << "Quiz saved successfully!" << endl;
        setColor(RESET);
      } else {
        setColor(RED);
        cout << "Warning: Quiz created but NOT saved to file (will be lost on "
                "exit)!"
             << endl;
        setColor(RESET);
      }
    }
    if (choice == 3) { // Edit Quiz
      string quizid2;
      setColor(YELLOW);
      cout << "Enter Quiz ID to edit: ";
      setColor(RESET);
      cin >> quizid2;
      bool found = false;
      for (int i = 0; i < quiz_count; i++) {
        if (quizzes[i].quiz_id == quizid2) {
          setColor(CYAN);
          cout << "Editing Quiz: " << quizzes[i].title << endl;
          cout << "1. Edit Metadata (Title, Description, Subject, Timer)"
               << endl;
          cout << "2. Add Question" << endl;
          cout << "3. Delete Question" << endl;
          cout << "4. Modify Existing Question" << endl;
          setColor(YELLOW);
          cout << "Enter Choice: ";
          setColor(RESET);
          int editChoice;
          if (!(cin >> editChoice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            editChoice = 0;
          }
          cin.ignore(1000, '\n');

          if (editChoice == 1) { // Edit Metadata-data about data
            setColor(YELLOW);
            cout << "Enter new Title (current: " << quizzes[i].title << "): ";
            setColor(RESET);
            string newTitle;
            getline(cin, newTitle);
            if (!newTitle.empty()) {
              replace(newTitle.begin(), newTitle.end(), ' ', '_');
              quizzes[i].title = newTitle;
            }

            setColor(YELLOW);
            cout << "Enter new Description (current: " << quizzes[i].description
                 << "): ";
            setColor(RESET);
            string newDesc;
            getline(cin, newDesc);
            if (!newDesc.empty()) {
              replace(newDesc.begin(), newDesc.end(), ' ', '_');
              quizzes[i].description = newDesc;
            }

            setColor(YELLOW);
            cout << "Enter new Subject (current: " << quizzes[i].subject
                 << "): ";
            setColor(RESET);
            string newSubject;
            getline(cin, newSubject);
            if (!newSubject.empty()) {
              replace(newSubject.begin(), newSubject.end(), ' ', '_');
              quizzes[i].subject = newSubject;
            }

            setColor(YELLOW);
            cout << "Enter new Timer (current: " << quizzes[i].timer << "): ";
            setColor(RESET);
            int newTimer;
            string strTimer;
            getline(cin, strTimer);
            if (!strTimer.empty()) {
              newTimer = atoi(strTimer.c_str());
              if (newTimer > 0)
                quizzes[i].timer = newTimer;
            }
            savequiz(quizzes, quiz_count);
            setColor(GREEN);
            cout << "Quiz metadata updated!" << endl;
            setColor(RESET);

          } else if (editChoice == 2) { // Add Question
            int newTotal = quizzes[i].total + 1;
            Question *newQues = new Question[newTotal];
            // Copy existing
            for (int k = 0; k < quizzes[i].total; k++) {
              newQues[k] = quizzes[i].ques[k];
            }
            // Add new question
            setColor(BLUE);
            cout << "Adding Question " << newTotal << ":" << endl;
            setColor(RESET);
            cout << "Enter Question Text: ";
            getline(cin, newQues[newTotal - 1].q);

            cout << "Is this a True/False question? (y/n): ";
            char isTF;
            cin >> isTF;
            cin.ignore();
            if (tolower(isTF) == 'y') {
              newQues[newTotal - 1].a = "True";
              newQues[newTotal - 1].b = "False";
              newQues[newTotal - 1].c = "-";
              newQues[newTotal - 1].d = "-";
              cout << "Enter Correct Option (A/B): ";
              cin >> newQues[newTotal - 1].correct;
              cin.ignore();
            } else {
              cout << "Enter Option A: ";
              getline(cin, newQues[newTotal - 1].a);
              cout << "Enter Option B: ";
              getline(cin, newQues[newTotal - 1].b);
              cout << "Enter Option C: ";
              getline(cin, newQues[newTotal - 1].c);
              cout << "Enter Option D: ";
              getline(cin, newQues[newTotal - 1].d);
              cout << "Enter Correct Option (A/B/C/D): ";
              cin >> newQues[newTotal - 1].correct;
              cin.ignore();//To ignore new line
            }

            delete[] quizzes[i].ques;//Space becomes free
            quizzes[i].ques = newQues;
            quizzes[i].total = newTotal;

            savequiz(quizzes, quiz_count);
            setColor(GREEN);
            cout << "Question added successfully!" << endl;
            setColor(RESET);

          } else if (editChoice == 3) { // Delete Question
            if (quizzes[i].total <= 1) {
              setColor(RED);
              cout << "Cannot delete the only question!" << endl;
              setColor(RESET);
            } else {
              cout << "Select Question to Delete (1-" << quizzes[i].total
                   << "): " << endl;
              for (int k = 0; k < quizzes[i].total; k++) {
                cout << k + 1 << ". " << quizzes[i].ques[k].q << endl;
              }
              int delIdx;
              cout << "Enter Number: ";
              if (cin >> delIdx && delIdx >= 1 && delIdx <= quizzes[i].total) {
                int newTotal = quizzes[i].total - 1;
                Question *newQues = new Question[newTotal];
                int destIdx = 0;
                for (int k = 0; k < quizzes[i].total; k++) {
                  if (k != delIdx - 1) {
                    newQues[destIdx++] = quizzes[i].ques[k];
                  }
                }
                delete[] quizzes[i].ques;
                quizzes[i].ques = newQues;
                quizzes[i].total = newTotal;
                savequiz(quizzes, quiz_count);
                setColor(GREEN);
                cout << "Question deleted successfully!" << endl;
                setColor(RESET);
              } else {
                setColor(RED);
                cout << "Invalid Question Number!" << endl;
                setColor(RESET);
              }
              cin.ignore(1000, '\n');
            }

          } else if (editChoice == 4) { // Modify Question
            cout << "Select Question to Modify (1-" << quizzes[i].total
                 << "): " << endl;
            for (int k = 0; k < quizzes[i].total; k++) {
              cout << k + 1 << ". " << quizzes[i].ques[k].q << endl;
            }
            int modIdx;
            cout << "Enter Number: ";
            if (cin >> modIdx && modIdx >= 1 && modIdx <= quizzes[i].total) {
              cin.ignore(1000, '\n');
              int idx = modIdx - 1;

              setColor(YELLOW);
              cout << "Enter new Question Text (current: "
                   << quizzes[i].ques[idx].q << "): ";
              setColor(RESET);
              string newQ;
              getline(cin, newQ);
              if (!newQ.empty())
                quizzes[i].ques[idx].q = newQ;
              cout << "Modify Options? (y/n): ";
              char modOpt;
              cin >> modOpt;
              cin.ignore();
              if (tolower(modOpt) == 'y') {
                cout << "Example: If converting to True/False, enter True for "
                        "Opt A, False for Opt B."
                     << endl;
                cout << "Enter Option A (" << quizzes[i].ques[idx].a << "): ";
                getline(cin, newQ);
                if (!newQ.empty())
                  quizzes[i].ques[idx].a = newQ;
                cout << "Enter Option B (" << quizzes[i].ques[idx].b << "): ";
                getline(cin, newQ);
                if (!newQ.empty())
                  quizzes[i].ques[idx].b = newQ;
                cout << "Enter Option C (" << quizzes[i].ques[idx].c << "): ";
                getline(cin, newQ);
                if (!newQ.empty())
                  quizzes[i].ques[idx].c = newQ;
                cout << "Enter Option D (" << quizzes[i].ques[idx].d << "): ";
                getline(cin, newQ);
                if (!newQ.empty())
                  quizzes[i].ques[idx].d = newQ;
              }

              cout << "Modify Correct Answer? (y/n): ";
              cin >> modOpt;
              cin.ignore();
              if (tolower(modOpt) == 'y') {
                cout << "Enter Correct Option (" << quizzes[i].ques[idx].correct
                     << "): ";
                cin >> quizzes[i].ques[idx].correct;
                cin.ignore();
              }
              savequiz(quizzes, quiz_count);
              setColor(GREEN);
              cout << "Question updated successfully!" << endl;
              setColor(RESET);

            } else {
              setColor(RED);
              cout << "Invalid Question Number!" << endl;
              setColor(RESET);
              cin.ignore(1000, '\n');
            }
          }
          found = true;
          break;
        }
      }
      if (!found) {
        setColor(RED);
        cout << "Quiz not found!" << endl;
        setColor(RESET);
      }
    }
    if (choice == 4) { // Assign Quiz to Class
      string qid, className;
      setColor(YELLOW);
      cout << "Enter Quiz ID to Assign: ";
      setColor(RESET);
      cin >> qid;
      setColor(YELLOW);
      cout << "Enter Class Name (Designation) to Assign to: ";
      setColor(RESET);
      cin >> className; // Single word class name like 'BSCS'

      // verify quiz exists
      bool exists = false;
      for (int i = 0; i < quiz_count; i++) {
        if (quizzes[i].quiz_id == qid) {
          exists = true;
          break;
        }
      }
      if (exists) {
        saveAssignment(qid, className);
        setColor(GREEN);
        cout << "Quiz assigned successfully to class: " << className << endl;
        setColor(RESET);
      } else {
        setColor(RED);
        cout << "Quiz ID not found!" << endl;
        setColor(RESET);
      }
    }
    if (choice == 5) { // Results and Grading
      int rChoice;
      do {
        setColor(CYAN);
        cout << "\nResults and Grading Menu:" << endl;
        setColor(RESET);
        cout << "1. View the quizzes marks of class" << endl;
        cout << "2. View the quizzes marks of student" << endl;
        cout << "3. Assign grades based on quizzes marks for each subject"
             << endl;
        cout << "4. Display the result of class" << endl;
        cout << "5. Back" << endl;
        setColor(YELLOW);
        cout << "Enter Choice: ";
        setColor(RESET);
        if (!(cin >> rChoice)) {
          cin.clear();
          cin.ignore(1000, '\n');
          rChoice = 0;
        } else {
          cin.ignore(1000, '\n');
        }

        if (rChoice >= 1 && rChoice <= 4) {
          string filterClass = "";
          string filterStudent = "";
		  if (rChoice == 1 || rChoice == 4) { // Class Filters
            setColor(YELLOW);
            cout << "Enter Class Name (Designation): ";
            setColor(RESET);
            cin >> filterClass;
          } else if (rChoice == 2) { // Student Filter
            setColor(YELLOW);
            cout << "Enter Student ID: ";
            setColor(RESET);
            cin >> filterStudent;
          }
          // rChoice == 3 needs no input, just show all

          setColor(CYAN);
          if (rChoice == 1 || rChoice == 4)
            cout << "\nResults for Class: " << filterClass << endl;
          else if (rChoice == 2)
            cout << "\nResults for Student: " << filterStudent << endl;
          else
            cout << "\nAssignments and Grades (All Subjects):" << endl;

          //For enhancing table header
          cout << left << setw(15) << "Student ID" << setw(15) << "Class"
               << setw(15) << "Quiz ID" << setw(20) << "Subject" << setw(10)
               << "Score" << setw(10) << "Grade" << endl;
          cout << string(90, '-') << endl;
          setColor(RESET);

          bool resultFound = false;
          for (int i = 0; i < result_count; i++) {
            // Find Student Details (Class)
            string sClass = "Unknown";
            for (int u = 0; u < user_count; u++) {
              if (user[u].id == result[i].student_id) {
                sClass = user[u].designation;
                break;
              }
            }

            // Find Quiz Details (Subject)
            string qSubject = "Unknown";
            for (int q = 0; q < quiz_count; q++) {
              if (quizzes[q].quiz_id == result[i].quiz_id) {
                qSubject = formatDisplay(
                    quizzes[q].subject); // Use helper to show spaces
                break;
              }
            }

            // Apply Filters
            bool show = false;
            if (rChoice == 3)
              show = true; // Show All (Assign grades view)
            else if ((rChoice == 1 || rChoice == 4) && sClass == filterClass)
              show = true;
            else if (rChoice == 2 && result[i].student_id == filterStudent)
              show = true;

            if (show) {
              cout << left << setw(15) << result[i].student_id << setw(15)
                   << sClass << setw(15) << result[i].quiz_id << setw(20)
                   << qSubject << setw(10) << result[i].score << setw(10)
                   << result[i].grade << endl;
              resultFound = true;
            }
          }
          if (!resultFound) {
            setColor(RED);
            cout << "No matching results found." << endl;
            setColor(RESET);
          }
        }
      } while (rChoice != 5);
    }
    if (choice == 6) {
      setColor(WHITE);
      cout << "\nLogging out..." << endl;
      setColor(RESET);
    }
  } while (choice != 6);
}
// Helper for Class Assignment
void saveAssignment(string quiz_id, string class_name) {
  ofstream f("quiz_assignments.txt", ios::app);
  f << quiz_id << " " << class_name << endl;
  f.close();
}

bool checkAssignment(string quiz_id, string student_class) {
  ifstream f("quiz_assignments.txt");
  if (!f.is_open())
    return true; // No file means there is no assignment

  string qid, cls;
  bool hasRestrictions = false;
  bool isAuthorized = false;

  while (f >> qid >> cls) {
    if (qid == quiz_id) {
      hasRestrictions = true;
      if (cls == student_class) {
        isAuthorized = true;
      }
    }
  }
  f.close();

  if (!hasRestrictions)
    return true;       // Not assigned to any class -Global
  return isAuthorized; // Assigned-check if authorized
}

// Helper to replace underscores with spaces for display
string formatDisplay(string s) {
  replace(s.begin(), s.end(), '_', ' ');
  return s;
}

void studentdashboard(Users *user, int user_count, Quiz *quizzes,
                      int quiz_count, Result *result, int &result_count,
                      string studentID) // Menu and features of student
{
  int choice;

  // Find student's designation (Class)
  string studentDesignation = "";
  for (int i = 0; i < user_count; i++) {
    if (user[i].id == studentID) {
      studentDesignation = user[i].designation;
      break;
    }
  }

  // State for pending submission
  bool hasPending = false;
  Quiz pendingQuiz;
  int pendingScore = 0;
  char pendingGrade = 'F';

  do {
    setColor(BLUE);
    cout << "\nStudent's Dashboard (" << studentDesignation << ")" << endl;
    setColor(RESET);
    cout << "1. Update information" << endl;
    cout << "2. Taking Quiz" << endl;
    cout << "3. Submit Quiz" << endl;
    cout << "4. View Result" << endl;
    cout << "5. View Grades of each subject" << endl;
    cout << "6. Logout" << endl;
    setColor(YELLOW);
    cout << "Enter Choice: ";
    setColor(RESET);
    if (!(cin >> choice)) {
      cin.clear();
      cin.ignore(1000, '\n');
      choice = 0;
    } else {
      cin.ignore(1000, '\n');
    }

    if (choice == 1) { // For updating information
      bool found = false;
      for (int i = 0; i < user_count; i++) {
        if (user[i].id == studentID) {
          found = true;
          setColor(CYAN);
          cout << "Update Profile: " << user[i].name << endl;
          setColor(RESET);

          cout << "Enter new name (current: " << user[i].name << "): ";
          string newName;
          getline(cin, newName);
          if (!newName.empty())
            user[i].name = newName;

          cout << "Enter new password (current: " << user[i].password << "): ";
          string newPass;
          getline(cin, newPass);
          if (!newPass.empty())
            user[i].password = newPass;

          cout << "Enter new contact (current: " << user[i].contact << "): ";
          string newContact;
          getline(cin, newContact);
          if (!newContact.empty())
            user[i].contact = newContact;

          saveuser(user, user_count);
          setColor(GREEN);
          cout << "Information updated successfully!" << endl;
          setColor(RESET);
          break;
        }
      }
      if (!found) {
        setColor(RED);
        cout << "Error: User ID not found in database." << endl;
        setColor(RESET);
      }

    } else if (choice == 2) { // Take Quiz
      if (hasPending) {
        setColor(RED);
        cout << "You already have a pending submission! Please submit (Option "
                "3) before taking another."
             << endl;
        setColor(RESET);
        continue;
      }
      //showing available quizzes
      setColor(CYAN);
      cout << "\n--- Available Quizzes for Attempt ---" << endl;
      cout << left << setw(10) << "Quiz ID" << setw(20) << "Title" << setw(15)
           << "Subject" << endl;
      setColor(RESET);
      for (int i = 0; i < quiz_count; i++) {
        if (checkAssignment(quizzes[i].quiz_id, studentDesignation)) {
          cout << left << setw(10) << quizzes[i].quiz_id << setw(20)
               << formatDisplay(quizzes[i].title) << setw(15)
               << formatDisplay(quizzes[i].subject) << endl;
        }
      }
      cout << string(45, '-') << endl;//To make output more friendly when user sees it

      string quiz_id_to_attempt;
      setColor(YELLOW);
      cout << "Enter quiz ID to attempt: ";
      setColor(RESET);
      cin >> quiz_id_to_attempt;

      Quiz q;
      bool found = false;

      for (int i = 0; i < quiz_count; i++) {
        if (quizzes[i].quiz_id == quiz_id_to_attempt) {
          if (!checkAssignment(quizzes[i].quiz_id, studentDesignation)) {
            setColor(RED);
            cout << "You are not authorized to take this quiz!" << endl;
            setColor(RESET);
            found = false;
            break;
          }
          q = quizzes[i];
          found = true;
          break;
        }
      }

      if (!found) {
        if (found == false && studentDesignation != "") {
        }
        setColor(RED);
        cout << "Quiz ID not found/authorized!" << endl;
        setColor(RESET);
      } else {
        int score = 0;
        char ans;
      //No dynamic feedback arrays are used;scoring is done immediately during the pending grading phase
        srand(time(0));
        int *indices = new int[q.total];
        for (int k = 0; k < q.total; k++)
          indices[k] = k;
        random_shuffle(indices, indices + q.total);

        for (int j = 0; j < q.total; j++) {
          int qIdx = indices[j];
          setColor(BLUE);
          cout << "\nQuestion " << j + 1 << ": " << q.ques[qIdx].q << endl;
          setColor(RESET);

          string options[4] = {q.ques[qIdx].a, q.ques[qIdx].b, q.ques[qIdx].c,
                               q.ques[qIdx].d};
          char originalCorrect = toupper(q.ques[qIdx].correct);
          string correctAnswerString = "";
          if (originalCorrect == 'A')
            correctAnswerString = options[0];
          else if (originalCorrect == 'B')
            correctAnswerString = options[1];
          else if (originalCorrect == 'C')
            correctAnswerString = options[2];
          else if (originalCorrect == 'D')
            correctAnswerString = options[3];

          int optIndices[4] = {0, 1, 2, 3};
          random_shuffle(optIndices, optIndices + 4);

          cout << "A: " << options[optIndices[0]] << endl;
          cout << "B: " << options[optIndices[1]] << endl;
          cout << "C: " << options[optIndices[2]] << endl;
          cout << "D: " << options[optIndices[3]] << endl;

          char newCorrectChar;
          if (options[optIndices[0]] == correctAnswerString)
            newCorrectChar = 'A';
          else if (options[optIndices[1]] == correctAnswerString)
            newCorrectChar = 'B';
          else if (options[optIndices[2]] == correctAnswerString)
            newCorrectChar = 'C';
          else if (options[optIndices[3]] == correctAnswerString)
            newCorrectChar = 'D';

          setColor(BLUE);
          cout << "Enter answer (A/B/C/D): ";
          setColor(RESET);
          cin >> ans;

          if (toupper(ans) == newCorrectChar)
            score++;
        }
        delete[] indices;

        // Storing to pending state
        pendingQuiz = q;
        pendingScore = score;
        pendingGrade = assigngrade(score, q.total);
        hasPending = true;

        setColor(GREEN);
        cout << "\nQuiz Attempt Completed!" << endl;
        setColor(RESET);
        cout << "Please go to Option 3 (Submit Quiz) to finalize your result."
             << endl;
      }

    } else if (choice == 3) { // Submit Quiz
      if (!hasPending) {
        setColor(RED);
        cout << "No quiz attempt pending submission. Please take a quiz first."
             << endl;
        setColor(RESET);
      } else {
        result[result_count].student_id = studentID;
        result[result_count].quiz_id = pendingQuiz.quiz_id;
        result[result_count].score = pendingScore;
        result[result_count].grade = pendingGrade;
        result_count++;

        saveresult(result, result_count);

        setColor(GREEN);
        cout << "\nQuiz Submitted Successfully!" << endl;
        setColor(RESET);
        cout << "Total Score: " << pendingScore << " / " << pendingQuiz.total
             << " | Grade: " << pendingGrade << endl;

        hasPending = false; // Reset state
      }

    } else if (choice == 4) { // View Result
      setColor(CYAN);
      cout << "\nYour Quiz Results:" << endl;
      cout << left << setw(15) << "Quiz ID" << setw(10) << "Score" << setw(10)
           << "Grade" << endl;
      cout << string(40, '-') << endl;
      setColor(RESET);
      bool hasResults = false;
      for (int i = 0; i < result_count; i++) {
        if (result[i].student_id == studentID) {
          cout << left << setw(15) << result[i].quiz_id << setw(10)
               << result[i].score << setw(10) << result[i].grade << endl;
          hasResults = true;
        }
      }
      if (!hasResults)
        cout << "No results found." << endl;

    } else if (choice == 5) { // View Grades of each subject
      setColor(CYAN);
      cout << "\nSubject-wise Grades:" << endl;
      cout << left << setw(25) << "Subject" << setw(10) << "Grade" << setw(15)
           << "Quiz ID" << endl;
      cout << string(50, '-') << endl;
      setColor(RESET);
      bool hasResults = false;
      for (int i = 0; i < result_count; i++) {
        if (result[i].student_id == studentID) {
          string subj = "Unknown";
          for (int k = 0; k < quiz_count; k++) {
            if (quizzes[k].quiz_id == result[i].quiz_id) {
              subj = formatDisplay(quizzes[k].subject);
              break;
            }
          }
          cout << left << setw(25) << subj << setw(10) << result[i].grade
               << setw(15) << result[i].quiz_id << endl;//Formatting of Column
          hasResults = true;
        }
      }
      if (!hasResults)
        cout << "No graded subjects found." << endl;

    } else if (choice == 6) { // Logout
      setColor(WHITE);
      cout << "Logging out..." << endl;
      setColor(RESET);
    } else {
      setColor(RED);
      cout << "Invalid choice! Try again." << endl;
      setColor(RESET);
    }
  } while (choice != 6);
}

// Main program entry point
int main() {

  Users *user;
  Result *result;
  Quiz *quiz;

  int user_count = loadusers(user);
  int quiz_count = loadquiz(quiz);
  int result_count = loadresult(result);

  setColor(BLUE);
  cout << "\n\t****************************" << endl;
  cout << "\t*   The Smart Quiz Maker   *" << endl;
  cout << "\t****************************" << endl;
  setColor(RESET);

  int choice;
  do {
    choice = 0;
    setColor(CYAN);
    cout << "\nSelect Role:" << endl;
    setColor(RESET);
    cout << "1. Admin" << endl;
    cout << "2. Teacher" << endl;
    cout << "3. Student" << endl;
    cout << "4. Exit" << endl;
    setColor(YELLOW);
    cout << "Enter Choice: ";
    setColor(RESET);
    if (!(cin >> choice)) {
      cin.clear();
      cin.ignore(1000, '\n');
      choice = 0;
    } else {
      cin.ignore(1000, '\n');
    }

    switch (choice) {

    case 1: {
      string admin_id = login(user, user_count, "admin");
      if (admin_id != "")
        admindashboard(user, user_count, quiz, quiz_count, result,
                       result_count);
      else {
        setColor(RED);
        cout << "Invalid Input/Login Failed!" << endl;
        setColor(RESET);
      }
      break;
    }

    case 2: {
      string teacher_id = login(user, user_count, "teacher");
      if (teacher_id != "")
        teacherdashboard(user, user_count, quiz, quiz_count, result,
                         result_count, teacher_id);
      else {
        setColor(RED);
        cout << "Invalid Login!" << endl;
        setColor(RESET);
      }
      break;
    }

    case 3: {
      string student_id = login(user, user_count, "student");
      if (student_id != "")
        studentdashboard(user, user_count, quiz, quiz_count, result,
                         result_count, student_id);
      else {
        setColor(RED);
        cout << "Invalid Input!" << endl;
        setColor(RESET);
      }
      break;
    }

    case 4:
      setColor(RED);
      cout << "Exiting... Goodbye!" << endl;
      setColor(RESET);
      break;

    default:
      setColor(RED);
      cout << "Invalid choice! Please try again." << endl;
      setColor(RESET);
    }

  } while (choice != 4);

  for (int i = 0; i < quiz_count; i++) {
    delete[] quiz[i].ques;
  }
  delete[] quiz;//Space becomes free in all
  delete[] user;
  delete[] result;

  return 0;
}