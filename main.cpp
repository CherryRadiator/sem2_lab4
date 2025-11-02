#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <memory>

// --- 1. ПРЕДВАРИТЕЛЬНОЕ ОБЪЯВЛЕНИЕ (Forward Declaration) ---
// Объявляем класс Student, чтобы Course мог на него ссылаться.
// Без этого компилятор не знает, что такое Student, когда видит его в Course.
class Student;
// -----------------------------------------------------------

// --- КОМПОЗИЦИЯ: ЧАСТЬ (Syllabus) ---
// Syllabus (Учебная программа) не может существовать без Course.
class Syllabus
{
public:
  std::string programInfo;

  Syllabus(const std::string &info) : programInfo(info) {}

  void displayInfo() const
  {
    std::cout << " - Учебная программа: " << programInfo << std::endl;
  }
};

class Student
{
public:
  std::string name;
  int studentID;

  Student(const std::string &n, int id) : name(n), studentID(id) {}

  void displayStudentInfo() const
  {
    std::cout << name << " (ID: " << studentID << ") ";
  }

  const std::string &getName() const { return name; }
  int getID() const { return studentID; }
};

class Course
{
private:
  Syllabus syllabus;

public:
  std::string title;
  std::string description;
  int durationWeeks;
  std::string lecturer;

  std::vector<Student *> enrolledStudents;

  Course(const std::string &t, const std::string &d, int dur, const std::string &l, const std::string &sInfo)
      : title(t), description(d), durationWeeks(dur), lecturer(l), syllabus(sInfo) // <-- Композиция (инициализация syllabus)
  {
  }

  void enrollStudent(Student *student)
  {
    enrolledStudents.push_back(student);
  }

  void displayEnrolledStudents() const
  {
    std::cout << " - Записанные студенты (" << enrolledStudents.size() << "): ";
    if (enrolledStudents.empty())
    {
      std::cout << "Нет." << std::endl;
      return;
    }
    for (size_t i = 0; i < enrolledStudents.size(); ++i)
    {
      enrolledStudents[i]->displayStudentInfo();
      if (i < enrolledStudents.size() - 1)
      {
        std::cout << ", ";
      }
    }
    std::cout << std::endl;
  }

  void displayCourseInfo() const
  {
    std::cout << "Курс: " << title << " (" << lecturer << ") " << std::endl;
    std::cout << " - Описание: " << description << std::endl;
    std::cout << " - Длительность: " << durationWeeks << " недель" << std::endl;
    syllabus.displayInfo();
    displayEnrolledStudents();
  }

  const std::string &getLecturer() const { return lecturer; }
  const std::string &getTitle() const { return title; }
  const std::vector<Student *> &getEnrolledStudents() const { return enrolledStudents; }
};

class Curriculum
{
private:
  std::string name;
  std::vector<Course *> courses;

public:
  Curriculum(const std::string &n) : name(n) {}

  void addCourse(Course *course)
  {
    courses.push_back(course);
  }

  void displayCurriculum() const
  {
    std::cout << "\n --- Учебный план: " << name << " ---" << std::endl;
    if (courses.empty())
    {
      std::cout << "Курсы пока не добавлены." << std::endl;
    }
    for (const auto *course : courses)
    {
      course->displayCourseInfo();
    }
  }

  const std::string &getName() const { return name; }

  const std::vector<Course *> &getCourses() const
  {
    return courses;
  }
};

class EducationalPlatform
{
private:
  std::vector<Curriculum> curricula;

public:
  void addCurriculum(const Curriculum &c)
  {
    curricula.push_back(c);
  }

  void displayAllCourses() const
  {
    std::cout << "\n======================================\nВСЕ КУРСЫ НА ПЛАТФОРМЕ\n======================================\n";
    for (const auto &curriculum : curricula)
    {
      curriculum.displayCurriculum();
    }
  }

  void searchByLecturer(const std::string &lecturerName) const
  {
    std::cout << "\n======================================\nПОИСК КУРСОВ ПО ПРЕПОДАВАТЕЛЮ: " << lecturerName << "\n======================================\n";

    bool found = false;
    for (const auto &curriculum : curricula)
    {
      for (const auto *course : curriculum.getCourses())
      {
        if (course->getLecturer() == lecturerName)
        {
          std::cout << " [Найдено в плане " << curriculum.getName() << "] -> " << course->getTitle() << std::endl;
          found = true;
        }
      }
    }

    if (!found)
    {
      std::cout << "Курсы преподавателя " << lecturerName << " не найдены." << std::endl;
    }
  }

  void searchByStudent(const std::string &studentName) const
  {
    std::cout << "\n======================================\nПОИСК КУРСОВ ДЛЯ СТУДЕНТА: " << studentName << "\n======================================\n";

    bool found = false;
    for (const auto &curriculum : curricula)
    {
      for (const auto *course : curriculum.getCourses())
      {
        for (const auto *student : course->getEnrolledStudents())
        {
          if (student->getName() == studentName)
          {
            std::cout << " [Студент " << studentName << " записан] -> " << course->getTitle() << " (Преподаватель: " << course->getLecturer() << ")" << std::endl;
            found = true;
            break;
          }
        }
      }
    }

    if (!found)
    {
      std::cout << "Студент " << studentName << " не записан ни на один курс." << std::endl;
    }
  }
};

int main()
{
  Student s1("Иванов Петр", 1001);
  Student s2("Сидорова Мария", 1002);
  Student s3("Дмитриев Олег", 1003);

  Course c1("ООП на C++", "Основы ООП", 8, "Проф. В.В. Долгов", "Включает классы, наследование, полиморфизм.");
  Course c2("Алгоритмы", "Введение в структуры данных", 12, "А.А. Скляренко", "Сортировки и поиск.");
  Course c3("Базы Данных", "Основы SQL", 10, "Проф. В.В. Долгов", "Реляционные и нереляционные БД.");

  c1.enrollStudent(&s1);
  c1.enrollStudent(&s2);
  c2.enrollStudent(&s1);
  c3.enrollStudent(&s3);

  Curriculum progCurriculum("Программная инженерия");

  progCurriculum.addCourse(&c1);
  progCurriculum.addCourse(&c2);

  Curriculum infoCurriculum("Информатика");
  infoCurriculum.addCourse(&c3);

  EducationalPlatform platform;
  platform.addCurriculum(progCurriculum);
  platform.addCurriculum(infoCurriculum);

  platform.displayAllCourses();

  platform.searchByLecturer("Проф. В.В. Долгов");

  platform.searchByStudent("Иванов Петр");
  platform.searchByStudent("Дмитриев Олег");

  return 0;
}
