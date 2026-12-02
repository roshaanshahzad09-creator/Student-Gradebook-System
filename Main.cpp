#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// Student record
struct student
{
    int id;
    string name;
    int subject_count;
    string* subjects;
    int* subject_marks;
    float gpa;
    char grade;
};

// Used for subject-wise averages
struct subject_data
{
    string name;
    int total_marks;
    int count;
};

// Global variables
student* students = nullptr;
int student_count = 0;
int capacity = 0;
bool input_ended = false;

// Function prototypes
int read_int(string prompt, int min_value, int max_value);
bool read_line(string prompt, string& value);
void clear_students();
void load_students();
void save_students();
void calculate_gpa(student& s);
char determine_grade(float average_marks);
void display_all_students();
int find_student_index(int id);
void update_student_marks();
void add_student();
void remove_student();
void generate_report();
void save_ranking();
int* get_ranked_indices();
void display_student(const student& s);

// Read and validate an integer
int read_int(string prompt, int min_value, int max_value)
{
    string input;

    while (true)
    {
        cout << prompt;

        if (!getline(cin, input))
        {
            input_ended = true;
            return 0;
        }

        int i = 0;
        while (i < (int)input.length() &&
            (input[i] == ' ' || input[i] == '\t' || input[i] == '\r'))
            i++;

        bool negative = false;
        if (i < (int)input.length() && (input[i] == '-' || input[i] == '+'))
        {
            negative = (input[i] == '-');
            i++;
        }

        bool valid = (i < (int)input.length());
        long long value = 0;
        long long limit = 2147483647LL;
        if (negative)
            limit = 2147483648LL;

        while (i < (int)input.length() && input[i] >= '0' && input[i] <= '9')
        {
            int digit = input[i] - '0';
            if (value > limit / 10 ||
                (value == limit / 10 && digit > limit % 10))
            {
                valid = false;
            }
            else if (valid)
            {
                value = value * 10 + digit;
            }
            i++;
        }

        while (i < (int)input.length() &&
            (input[i] == ' ' || input[i] == '\t' || input[i] == '\r'))
            i++;

        if (i != (int)input.length())
            valid = false;

        if (negative)
            value = -value;

        if (valid && value >= min_value && value <= max_value)
            return (int)value;

        cout << "Invalid input. Enter a whole number between " << min_value
            << " and " << max_value << ".\n";
    }
}

// Read a non-empty line and remove unnecessary outer spaces
bool read_line(string prompt, string& value)
{
    while (true)
    {
        cout << prompt;

        if (!getline(cin, value))
        {
            input_ended = true;
            return false;
        }

        int first = 0;
        int last = (int)value.length() - 1;

        while (first <= last &&
            (value[first] == ' ' || value[first] == '\t' || value[first] == '\r'))
            first++;

        while (last >= first &&
            (value[last] == ' ' || value[last] == '\t' || value[last] == '\r'))
            last--;

        if (first <= last)
        {
            value = value.substr(first, last - first + 1);
            return true;
        }

        cout << "This field cannot be empty. Please try again.\n";
    }
}

// Release all dynamically allocated memory
void clear_students()
{
    for (int i = 0; i < student_count; i++)
    {
        delete[] students[i].subjects;
        delete[] students[i].subject_marks;
    }

    delete[] students;
    students = nullptr;
    student_count = 0;
    capacity = 0;
}

int main()
{
    load_students();

    cout << "=====================================================\n";
    cout << "             ===== STUDENT GRADEBOOK =====\n";
    cout << "=====================================================\n";

    while (true)
    {
        cout << "\nMENU:\n";
        cout << "1. Display All Students\n";
        cout << "2. Search by ID\n";
        cout << "3. Update Marks\n";
        cout << "4. Save Ranking\n";
        cout << "5. Generate Report\n";
        cout << "6. Save Data\n";
        cout << "7. Exit\n";
        cout << "8. Add Student\n";
        cout << "9. Remove Student\n";

        int choice = read_int("\nEnter your choice: ", 1, 9);

        if (input_ended)
            break;

        switch (choice)
        {
        case 1:
            display_all_students();
            break;

        case 2:
        {
            int search_id = read_int("Enter student ID: ", -2147483647, 2147483647);
            if (input_ended)
                break;

            int index = find_student_index(search_id);

            if (index == -1)
                cout << "Student not found.\n";
            else
                display_student(students[index]);

            break;
        }

        case 3:
            update_student_marks();
            break;

        case 4:
            save_ranking();
            break;

        case 5:
            generate_report();
            break;

        case 6:
            save_students();
            break;

        case 7:
            save_students();
            clear_students();
            cout << "Data saved. Exiting program...\n";
            return 0;

        case 8:
            add_student();
            break;

        case 9:
            remove_student();
            break;
        }

        if (input_ended)
            break;
    }

    // Save data automatically if the user closes input with EOF
    save_students();
    clear_students();
    cout << "\nInput ended. Data saved and program closed.\n";
    return 0;
}

// Load student records safely from file
void load_students()
{
    ifstream file("hifza.txt");

    if (!file)
    {
        cout << "No previous data file found. Starting with an empty gradebook.\n";
        return;
    }

    int loaded_count;
    if (!(file >> loaded_count) || loaded_count < 0 || loaded_count > 10000)
    {
        cout << "Error: Invalid student count in hifza.txt. Data was not loaded.\n";
        return;
    }

    file.ignore(10000, '\n');
    capacity = loaded_count;
    students = new student[capacity > 0 ? capacity : 1];
    student_count = 0;

    for (int i = 0; i < loaded_count; i++)
    {
        student current;
        current.subject_count = 0;
        current.subjects = nullptr;
        current.subject_marks = nullptr;
        current.gpa = 0;
        current.grade = 'F';

        if (!(file >> current.id))
        {
            cout << "Error: Invalid student ID in hifza.txt. Loading stopped.\n";
            clear_students();
            return;
        }
        file.ignore(10000, '\n');

        if (!getline(file, current.name) || current.name.length() == 0)
        {
            cout << "Error: Invalid student name in hifza.txt. Loading stopped.\n";
            clear_students();
            return;
        }

        if (find_student_index(current.id) != -1)
        {
            cout << "Error: Duplicate student ID in hifza.txt. Loading stopped.\n";
            clear_students();
            return;
        }

        if (!(file >> current.subject_count) || current.subject_count < 0 || current.subject_count > 1000)
        {
            cout << "Error: Invalid subject count in hifza.txt. Loading stopped.\n";
            clear_students();
            return;
        }
        file.ignore(10000, '\n');

        current.subjects = new string[current.subject_count];
        current.subject_marks = new int[current.subject_count];

        bool valid_record = true;

        for (int j = 0; j < current.subject_count; j++)
        {
            if (!getline(file, current.subjects[j]) || current.subjects[j].length() == 0)
            {
                valid_record = false;
                break;
            }

            if (!(file >> current.subject_marks[j]) || current.subject_marks[j] < 0 || current.subject_marks[j] > 100)
            {
                valid_record = false;
                break;
            }
            file.ignore(10000, '\n');

            for (int k = 0; k < j; k++)
            {
                if (current.subjects[k] == current.subjects[j])
                    valid_record = false;
            }

            if (!valid_record)
                break;
        }

        if (!valid_record)
        {
            delete[] current.subjects;
            delete[] current.subject_marks;
            cout << "Error: Invalid subject data in hifza.txt. Loading stopped.\n";
            clear_students();
            return;
        }

        students[student_count] = current;
        calculate_gpa(students[student_count]);
        student_count++;
    }

    cout << student_count << " student record(s) loaded successfully.\n";
}

// Save all student records
void save_students()
{
    ofstream file("hifza.txt");

    if (!file)
    {
        cout << "Error: Could not open hifza.txt.\n";
        return;
    }

    file << student_count << '\n';

    for (int i = 0; i < student_count; i++)
    {
        file << students[i].id << '\n';
        file << students[i].name << '\n';
        file << students[i].subject_count << '\n';

        for (int j = 0; j < students[i].subject_count; j++)
        {
            file << students[i].subjects[j] << '\n';
            file << students[i].subject_marks[j] << '\n';
        }
    }

    file.close();

    if (file.fail())
        cout << "Error: Data could not be written completely.\n";
    else
        cout << "Student data saved successfully.\n";
}

// Calculate GPA using the project's defined percentage bands
void calculate_gpa(student& s)
{
    if (s.subject_count == 0)
    {
        s.gpa = 0.0f;
        s.grade = 'F';
        return;
    }

    float total = 0;

    for (int i = 0; i < s.subject_count; i++)
        total += s.subject_marks[i];

    float average_marks = total / s.subject_count;

    if (average_marks >= 85)
        s.gpa = 4.0f;
    else if (average_marks >= 80)
        s.gpa = 3.7f;
    else if (average_marks >= 75)
        s.gpa = 3.3f;
    else if (average_marks >= 70)
        s.gpa = 3.0f;
    else if (average_marks >= 65)
        s.gpa = 2.7f;
    else if (average_marks >= 60)
        s.gpa = 2.3f;
    else if (average_marks >= 55)
        s.gpa = 2.0f;
    else if (average_marks >= 50)
        s.gpa = 1.0f;
    else
        s.gpa = 0.0f;

    s.grade = determine_grade(average_marks);
}

// Grade policy used by this project
char determine_grade(float average_marks)
{
    if (average_marks >= 80)
        return 'A';
    else if (average_marks >= 70)
        return 'B';
    else if (average_marks >= 55)
        return 'C';
    else if (average_marks >= 50)
        return 'D';
    else
        return 'F';
}

// Display one student's complete record
void display_student(const student& s)
{
    cout << "\n=================================\n";
    cout << "ID: " << s.id << '\n';
    cout << "Name: " << s.name << '\n';
    cout << "GPA: " << s.gpa << '\n';
    cout << "Grade: " << s.grade << '\n';
    cout << "Subjects:\n";

    for (int i = 0; i < s.subject_count; i++)
        cout << "  " << s.subjects[i] << ": " << s.subject_marks[i] << '\n';

    cout << "=================================\n";
}

// Display all student records
void display_all_students()
{
    if (student_count == 0)
    {
        cout << "No student records available.\n";
        return;
    }

    for (int i = 0; i < student_count; i++)
        display_student(students[i]);
}

// Find a student by ID
int find_student_index(int id)
{
    for (int i = 0; i < student_count; i++)
    {
        if (students[i].id == id)
            return i;
    }

    return -1;
}

// Update a student's subjects and marks
void update_student_marks()
{
    int id = read_int("Enter student ID to update: ", -2147483647, 2147483647);
    if (input_ended)
        return;

    int index = find_student_index(id);

    if (index == -1)
    {
        cout << "Student not found.\n";
        return;
    }

    int new_subject_count = read_int("Enter number of subjects (1-1000): ", 1, 1000);
    if (input_ended)
        return;

    string* new_subjects = new string[new_subject_count];
    int* new_marks = new int[new_subject_count];

    for (int i = 0; i < new_subject_count; i++)
    {
        while (true)
        {
            if (!read_line("Enter subject name: ", new_subjects[i]))
            {
                delete[] new_subjects;
                delete[] new_marks;
                return;
            }

            bool duplicate = false;
            for (int j = 0; j < i; j++)
            {
                if (new_subjects[j] == new_subjects[i])
                    duplicate = true;
            }

            if (!duplicate)
                break;

            cout << "This subject has already been entered. Try another name.\n";
        }

        new_marks[i] = read_int("Enter marks (0-100): ", 0, 100);
        if (input_ended)
        {
            delete[] new_subjects;
            delete[] new_marks;
            return;
        }
    }

    delete[] students[index].subjects;
    delete[] students[index].subject_marks;

    students[index].subjects = new_subjects;
    students[index].subject_marks = new_marks;
    students[index].subject_count = new_subject_count;

    calculate_gpa(students[index]);
    cout << "Student marks updated successfully.\n";
}

// Add a new student
void add_student()
{
    if (student_count >= 10000)
    {
        cout << "Maximum student limit (10000) has been reached.\n";
        return;
    }

    int id = read_int("Enter student ID: ", -2147483647, 2147483647);
    if (input_ended)
        return;

    if (find_student_index(id) != -1)
    {
        cout << "Error: This student ID already exists.\n";
        return;
    }

    string name;
    if (!read_line("Enter student name: ", name))
        return;

    int new_subject_count = read_int("Enter number of subjects (1-1000): ", 1, 1000);
    if (input_ended)
        return;

    string* new_subjects = new string[new_subject_count];
    int* new_marks = new int[new_subject_count];

    for (int i = 0; i < new_subject_count; i++)
    {
        while (true)
        {
            if (!read_line("Enter subject name: ", new_subjects[i]))
            {
                delete[] new_subjects;
                delete[] new_marks;
                return;
            }

            bool duplicate = false;
            for (int j = 0; j < i; j++)
            {
                if (new_subjects[j] == new_subjects[i])
                    duplicate = true;
            }

            if (!duplicate)
                break;

            cout << "This subject has already been entered. Try another name.\n";
        }

        new_marks[i] = read_int("Enter marks (0-100): ", 0, 100);
        if (input_ended)
        {
            delete[] new_subjects;
            delete[] new_marks;
            return;
        }
    }

    if (student_count == capacity)
    {
        int new_capacity = (capacity == 0) ? 10 : capacity * 2;
        student* temp = new student[new_capacity];

        for (int i = 0; i < student_count; i++)
            temp[i] = students[i];

        delete[] students;
        students = temp;
        capacity = new_capacity;
    }

    student& s = students[student_count];
    s.id = id;
    s.name = name;
    s.subject_count = new_subject_count;
    s.subjects = new_subjects;
    s.subject_marks = new_marks;

    calculate_gpa(s);
    student_count++;

    cout << "Student added successfully.\n";
}

// Remove a student by ID
void remove_student()
{
    int id = read_int("Enter student ID to remove: ", -2147483647, 2147483647);
    if (input_ended)
        return;

    int index = find_student_index(id);

    if (index == -1)
    {
        cout << "No student found with that ID.\n";
        return;
    }

    delete[] students[index].subjects;
    delete[] students[index].subject_marks;

    for (int i = index; i < student_count - 1; i++)
        students[i] = students[i + 1];

    student_count--;

    // Clear the unused last slot after shifting records
    students[student_count].subjects = nullptr;
    students[student_count].subject_marks = nullptr;
    students[student_count].subject_count = 0;

    cout << "Student removed successfully.\n";
}

// Return student indexes sorted by GPA (highest first)
int* get_ranked_indices()
{
    int* ranked_indices = new int[student_count > 0 ? student_count : 1];

    for (int i = 0; i < student_count; i++)
        ranked_indices[i] = i;

    for (int i = 0; i < student_count - 1; i++)
    {
        for (int j = i + 1; j < student_count; j++)
        {
            if (students[ranked_indices[i]].gpa < students[ranked_indices[j]].gpa)
            {
                int temp = ranked_indices[i];
                ranked_indices[i] = ranked_indices[j];
                ranked_indices[j] = temp;
            }
        }
    }

    return ranked_indices;
}

// Save and display GPA ranking; equal GPAs share the same rank
void save_ranking()
{
    ofstream file("rank.txt");

    if (!file)
    {
        cout << "Error: Could not open rank.txt.\n";
        return;
    }

    int* ranked_indices = get_ranked_indices();

    cout << "\n===== STUDENT RANKING =====\n";
    cout << "Rank\tID\tName\tGPA\tGrade\n";
    file << "Rank\tID\tName\tGPA\tGrade\n";

    int current_rank = 0;

    for (int i = 0; i < student_count; i++)
    {
        if (i == 0 || students[ranked_indices[i]].gpa != students[ranked_indices[i - 1]].gpa)
            current_rank = i + 1;

        const student& s = students[ranked_indices[i]];
        cout << current_rank << '\t' << s.id << '\t' << s.name << '\t'
            << s.gpa << '\t' << s.grade << '\n';
        file << current_rank << '\t' << s.id << '\t' << s.name << '\t'
            << s.gpa << '\t' << s.grade << '\n';
    }

    delete[] ranked_indices;
    file.close();

    if (file.fail())
        cout << "Error: Ranking could not be saved completely.\n";
    else
        cout << "Ranking saved to rank.txt.\n";
}

// Generate academic report
void generate_report()
{
    if (student_count == 0)
    {
        cout << "No data to generate report.\n";
        return;
    }

    ofstream report("report.txt");

    if (!report)
    {
        cout << "Error: Could not open report.txt.\n";
        return;
    }

    int* ranked_indices = get_ranked_indices();

    cout << "\n************** ACADEMIC REPORT **************\n";
    report << "************** ACADEMIC REPORT **************\n";

    report << "GPA is calculated using this project's percentage bands.\n";
    report << "All subjects have equal weight; credit hours are not used.\n";
    report << "85+=4.0, 80-84=3.7, 75-79=3.3, 70-74=3.0, 65-69=2.7, 60-64=2.3, 55-59=2.0, 50-54=1.0, below 50=0.0\n";

    cout << "\n===== TOP STUDENTS =====\n";
    report << "\n===== TOP STUDENTS =====\n";

    for (int i = 0; i < student_count && i < 3; i++)
    {
        const student& s = students[ranked_indices[i]];
        cout << s.name << " - GPA: " << s.gpa << '\n';
        report << s.name << " - GPA: " << s.gpa << '\n';
    }

    // Maximum possible unique subject entries
    int max_subject_entries = 0;
    for (int i = 0; i < student_count; i++)
        max_subject_entries += students[i].subject_count;

    subject_data* subj_data = new subject_data[max_subject_entries > 0 ? max_subject_entries : 1];
    int subj_count = 0;

    for (int i = 0; i < student_count; i++)
    {
        const student& s = students[i];

        for (int j = 0; j < s.subject_count; j++)
        {
            bool found = false;

            for (int k = 0; k < subj_count; k++)
            {
                if (subj_data[k].name == s.subjects[j])
                {
                    subj_data[k].total_marks += s.subject_marks[j];
                    subj_data[k].count++;
                    found = true;
                    break;
                }
            }

            if (!found)
            {
                subj_data[subj_count].name = s.subjects[j];
                subj_data[subj_count].total_marks = s.subject_marks[j];
                subj_data[subj_count].count = 1;
                subj_count++;
            }
        }
    }

    cout << "\n========== SUBJECT-WISE AVERAGES ==========\n";
    report << "\n========== SUBJECT-WISE AVERAGES ==========\n";

    for (int i = 0; i < subj_count; i++)
    {
        float average = (float)subj_data[i].total_marks / subj_data[i].count;
        cout << subj_data[i].name << ": " << average << '\n';
        report << subj_data[i].name << ": " << average << '\n';
    }

    delete[] subj_data;

    int pass_count = 0;

    for (int i = 0; i < student_count; i++)
    {
        if (students[i].grade != 'F')
            pass_count++;
    }

    int fail_count = student_count - pass_count;
    float pass_ratio = (float)pass_count / student_count * 100;
    float fail_ratio = (float)fail_count / student_count * 100;

    cout << "\n========== PASS/FAIL RATIO ==========\n";
    cout << "Passing marks: 50 or above.\n";
    cout << "Passed: " << pass_count << " (" << pass_ratio << "%)\n";
    cout << "Failed: " << fail_count << " (" << fail_ratio << "%)\n";

    report << "\n========== PASS/FAIL RATIO ==========\n";
    report << "Passing marks: 50 or above.\n";
    report << "Passed: " << pass_count << " (" << pass_ratio << "%)\n";
    report << "Failed: " << fail_count << " (" << fail_ratio << "%)\n";

    delete[] ranked_indices;
    report.close();

    if (report.fail())
        cout << "Error: Report could not be saved completely.\n";
    else
        cout << "Report saved to report.txt.\n";
}
