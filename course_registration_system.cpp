#include<iostream>
#include<vector>
#include<string>
#include<fstream>
#include<sstream>
#include<algorithm>
#include<stdexcept>
#include<limits>
using namespace std;
// Course Class
class Course {
public:
    string courseCode;
    string courseName;
    string instructor;
    string dayOfWeek;
    int startTime;   
    int endTime;
    int credits;
    Course() {}
    Course(string code, string name, string instr, string day, int start, int end, int cred)
        : courseCode(code), courseName(name), instructor(instr),
          dayOfWeek(day), startTime(start), endTime(end), credits(cred) {}
    void display() const{
        cout << "  [" << courseCode << "] " << courseName
             << " | Instructor: " << instructor
             << " | " << dayOfWeek
             << " " << formatTime(startTime) << "-" << formatTime(endTime)
             << " | Credits: " << credits << endl;
    }
    static string formatTime(int minutes){
        int h = minutes / 60;
        int m = minutes % 60;
        stringstream ss;
        ss << (h < 10 ? "0" : "") << h << ":" << (m < 10 ? "0" : "") << m;
        return ss.str();
    }
    static int parseTime(const string& timeStr){
        int h, m;
        char colon;
        stringstream ss(timeStr);
        ss >> h >> colon >> m;
        return h * 60 + m;
    }
};
// Student Class
class Student {
public:
    string studentId;
    string name;
    vector<string> registeredCourseCodes;
    Student() {}
    Student(string id, string n) : studentId(id), name(n) {}
    bool isEnrolledIn(const string& courseCode) const{
        return find(registeredCourseCodes.begin(), registeredCourseCodes.end(), courseCode) != registeredCourseCodes.end();
    }
    void display() const{
        cout << "Student: " << name << " (ID: " << studentId << ")" << endl;
        cout << "Registered Courses: ";
        if(registeredCourseCodes.empty()){
            cout << "None";
        }else{
            for(const string& code : registeredCourseCodes){
                cout << code << " ";
            }
        }
        cout << endl;
    }
};
// Exception Handling
class ConflictException : public runtime_error{
public:
    ConflictException(const string& msg) : runtime_error(msg) {}
};
class NotFoundException : public runtime_error{
public:
    NotFoundException(const string& msg) : runtime_error(msg) {}
};
// Registration Class
class RegistrationSystem{
private:
    vector<Course> allCourses;
    vector<Student> allStudents;
    Course* findCourse(const string& courseCode){
        for(auto& c : allCourses){
            if(c.courseCode == courseCode) return &c;
        }
        return nullptr;
    }
    Student* findStudent(const string& studentId){
        for(auto& s : allStudents){
            if(s.studentId == studentId) return &s;
        }
        return nullptr;
    }
public:
    void addCourse(const Course& c){
        if(findCourse(c.courseCode) != nullptr){
            throw invalid_argument("Course with code " + c.courseCode + " already exists!");
        }
        allCourses.push_back(c);
        cout << "Course " << c.courseCode << " added successfully.\n";
    }
    void addStudent(const Student& s){
        if(findStudent(s.studentId) != nullptr){
            throw invalid_argument("Student with ID " + s.studentId + " already exists!");
        }
        allStudents.push_back(s);
        cout << "Student " << s.name << " added successfully.\n";
    }
    // do time-ranges overlap karte hain ya nahi 
    bool isOverlapping(int start1, int end1, int start2, int end2) const {
        return start1 < end2 && start2 < end1;
    }
    // naya course, student ke existing courses se conflict karta hai ya nahi
    bool hasConflict(const Student& student, const Course& newCourse){
        for(const string& code : student.registeredCourseCodes) {
            Course* existing = findCourse(code);
            if(existing == nullptr) continue;
            if(existing->dayOfWeek == newCourse.dayOfWeek){
                if(isOverlapping(existing->startTime, existing->endTime, newCourse.startTime, newCourse.endTime)){
                    return true;
                }
            }
        }
        return false;
    }
    void enrollStudent(const string& studentId, const string& courseCode){
        Student* student = findStudent(studentId);
        if(student == nullptr){
            throw NotFoundException("Student " + studentId + " not found!");
        }
        Course* course = findCourse(courseCode);
        if(course == nullptr){
            throw NotFoundException("Course " + courseCode + " not found!");
        }
        if(student->isEnrolledIn(courseCode)){
            throw invalid_argument("Student already enrolled in " + courseCode);
        }
        if(hasConflict(*student, *course)){
            throw ConflictException("Schedule conflict! " + courseCode + " overlaps with an existing course on " + course->dayOfWeek);
        }
        student->registeredCourseCodes.push_back(courseCode);
        cout << "Successfully enrolled " << student->name << " in " << course->courseName << endl;
    }
    void displayAllCourses() const{
        cout << "\n--- All Available Courses ---" << endl;
        if(allCourses.empty()){
            cout << "  (No courses added yet)\n";
            return;
        }
        for(const auto& c : allCourses){
            c.display();
        }
    }
    void displayAllStudents() const{
        cout << "\n--- All Students ---" << endl;
        if(allStudents.empty()){
            cout << "  (No students added yet)\n";
            return;
        }
        for(const auto& s : allStudents){
            s.display();
        }
    }
    // File Handling
    void saveToFile(const string& filename){
        ofstream outFile(filename);
        if(!outFile.is_open()){
            throw runtime_error("Could not open file for writing: " + filename);
        }
        for(const auto& c : allCourses){
            outFile << "COURSE|" << c.courseCode << "|" << c.courseName << "|" << c.instructor << "|"
                    << c.dayOfWeek << "|" << c.startTime << "|" << c.endTime << "|" << c.credits << "\n";
        }
        for(const auto& s : allStudents){
            outFile << "STUDENT|" << s.studentId << "|" << s.name << "|";
            for(size_t i = 0; i < s.registeredCourseCodes.size(); i++){
                outFile << s.registeredCourseCodes[i];
                if(i != s.registeredCourseCodes.size() - 1) outFile << ",";
            }
            outFile << "\n";
        }
        outFile.close();
        cout << "Data saved to " << filename << endl;
    }
    void loadFromFile(const string& filename){
        ifstream inFile(filename);
        if(!inFile.is_open()){
            cout << "No existing file found (" << filename << ") — starting fresh.\n";
            return;
        }
        string line;
        while(getline(inFile, line)){
            if(line.empty()) continue;
            stringstream ss(line);
            string type;
            getline(ss, type, '|');
            if(type == "COURSE"){
                string code, name, instr, day, startStr, endStr, credStr;
                getline(ss, code, '|');
                getline(ss, name, '|');
                getline(ss, instr, '|');
                getline(ss, day, '|');
                getline(ss, startStr, '|');
                getline(ss, endStr, '|');
                getline(ss, credStr, '|');
                Course c(code, name, instr, day, stoi(startStr), stoi(endStr), stoi(credStr));
                allCourses.push_back(c);
            }
            else if(type == "STUDENT"){
                string id, name, coursesStr;
                getline(ss, id, '|');
                getline(ss, name, '|');
                getline(ss, coursesStr, '|');
                Student s(id, name);
                if(!coursesStr.empty()){
                    stringstream courseStream(coursesStr);
                    string code;
                    while (getline(courseStream, code, ',')){
                        s.registeredCourseCodes.push_back(code);
                    }
                }
                allStudents.push_back(s);
            }
        }
        inFile.close();
        cout << "Data loaded from " << filename << endl;
    }
};
// Getting Inputs
int getIntInput(){
    int value;
    while(!(cin >> value)){
        cout << "Invalid input. Please enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}
string getLineInput(){
    string value;
    getline(cin, value);
    return value;
}
// Main Function
int main(){
    RegistrationSystem system;
    const string FILENAME = "registration_data.txt";
    system.loadFromFile(FILENAME);
    int choice;
    do{
        cout << "\n===== University Course Registration System =====\n";
        cout << "1. Add Course\n";
        cout << "2. Add Student\n";
        cout << "3. Enroll Student in Course\n";
        cout << "4. Display All Courses\n";
        cout << "5. Display All Students\n";
        cout << "6. Save Data to File\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        choice = getIntInput();
        try{
            switch(choice){
                case 1: {
                    string code, name, instr, day, startStr, endStr;
                    int credits;
                    cout << "Enter course code (e.g. CS101): ";
                    code = getLineInput();
                    cout << "Enter course name: ";
                    name = getLineInput();
                    cout << "Enter instructor name: ";
                    instr = getLineInput();
                    cout << "Enter day of week (e.g. Monday): ";
                    day = getLineInput();
                    cout << "Enter start time (HH:MM, 24-hour format, e.g. 09:30): ";
                    startStr = getLineInput();
                    cout << "Enter end time (HH:MM, 24-hour format, e.g. 11:00): ";
                    endStr = getLineInput();
                    cout << "Enter credits: ";
                    credits = getIntInput();
                    int startMinutes = Course::parseTime(startStr);
                    int endMinutes = Course::parseTime(endStr);
                    if(startMinutes >= endMinutes){
                        cout << "ERROR: Start time must be before end time.\n";
                        break;
                    }
                    system.addCourse(Course(code, name, instr, day, startMinutes, endMinutes, credits));
                    break;
                }
                case 2: {
                    string id, name;
                    cout << "Enter student ID: ";
                    id = getLineInput();
                    cout << "Enter student name: ";
                    name = getLineInput();
                    system.addStudent(Student(id, name));
                    break;
                }
                case 3: {
                    string studentId, courseCode;
                    cout << "Enter student ID: ";
                    studentId = getLineInput();
                    cout << "Enter course code: ";
                    courseCode = getLineInput();
                    system.enrollStudent(studentId, courseCode);
                    break;
                }
                case 4:
                    system.displayAllCourses();
                    break;
                case 5:
                    system.displayAllStudents();
                    break;
                case 6:
                    system.saveToFile(FILENAME);
                    break;
                case 0:
                    cout << "Saving data before exit...\n";
                    system.saveToFile(FILENAME);
                    cout << "Goodbye!\n";
                    break;
                default:
                    cout << "Invalid choice, try again.\n";
            }
        }
        catch(const ConflictException& e){
            cout << "CONFLICT ERROR: " << e.what() << endl;
        }
        catch(const NotFoundException& e){
            cout << "NOT FOUND ERROR: " << e.what() << endl;
        }
        catch(const exception& e){
            cout << "ERROR: " << e.what() << endl;
        }
    }while(choice != 0);

    return 0;
}