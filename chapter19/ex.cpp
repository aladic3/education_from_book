//
// Created by Dmytrenko Kyrylo on 23.10.2026.
//
module;
#include <iostream>
#include <list>
#include <vector>
#include <span>
#include <__filesystem/path.h>

module chapter19;
import chapter18;


namespace ch19::ex {
void ex2_4() {
  //std::vector<ch18::try_::Somethink> a3 (3);
  //std::array<int, 5> a1 {1,2,3,4,5};
  //std::vector<int> a2 {};
  /*const auto path =
    std::filesystem::path(PROJECT_SOURCE_DIR) / "data" / "file1.txt";*/
  /*std::cout << path.string() <<
    '\t' << path.filename() << '\n';*/
  //std::ifstream file(path);

  //ch18::ex::File_handle file1 {path};
  //auto a = file1.get_separated_words_from_file();
  //ch19::try_::print_range(a.begin(),a.end());
  //auto ia1 = high(a1.begin(),a1.end());
  //auto ia2 = high(a2.begin(),a2.end());
  //auto ia3 = high(a3.begin(),a3.end());
  //ds
  int count = 0;
  double* jack_array = get_from_jack(count);
  auto jill_vector = get_from_jill();

  double* jack_high = high_v2(jack_array, jack_array + count);
  auto jill_high = high_v2(jill_vector.begin(), jill_vector.end());

  std::cout << "Jack high: " << *jack_high << "\nJill high: " << *jill_high;
  delete[] jack_array;
}

void ex5() {



  ch18::vector::Vector<std::string> str_v;
  ch18::vector::Vector<int> int_v;
  ch18::vector::Vector<float> float_v;

  std::cout << "input str v: ";
  std::cin >> str_v;
  std::cout << str_v;
  std::cout << "input int v: ";
  std::cin >> int_v;
  std::cout << int_v;
  std::cout << "input float v: ";
  std::cin >> float_v;
  std::cout << float_v;
}


void ex6() {
  const auto path = std::filesystem::path(PROJECT_SOURCE_DIR)
    / "data" / "document.txt";
  ch18::ex::File_handle file_handle {path};
  std::ifstream* input = file_handle.get_file();

  ch19::document::Document document;

  *input >> document;
  //document.find_and_replace("operation.\nIt", "GOD");
  //document.find_and_replace("operation.\n", "GOD");
  //document.find_and_replace("operation.", "GOD");
  document.find_and_replace("operation.", "GOD");


  std::cout << "Hmm";
}

decltype(auto) get_lexico_last_str(const std::vector<std::string>& vec) {
  auto result = vec.begin();

  for (auto it = vec.begin() + 1; it != vec.end(); ++it) {
    if (*it > *result) result = it;
  }

  return *result;
}


std::vector<double> copy_lst_vec(const std::list<int> &lst) {
  std::vector<double> res (lst.begin(), lst.end());
  return res;
}

std::vector<double> get_sorted_increasing(std::vector<double> vec) {
  std::qsort(
    vec.data(),
    vec.size(),
    sizeof(decltype(vec)::value_type),
    [](const void * x, const void *y) {
      const double arg1 = *static_cast<const double*>(x);
      const double arg2 = *static_cast<const double*>(y);

      auto res = arg1 <=> arg2;

      if (res < 0)
        return -1;

      if (res > 0)
        return 1;

      return 0;
    }
    );

  return vec;
}

void ex17() {
  ch18::vector::Ownership_vector<int> vec {1,2,3,4,5};
  int * a = new int(3);
  int * b = new int(2);
  int * c = new int(1);
  ch18::vector::Ownership_vector<int> vec2 {a,b,c};
  vec2.resize(10);
}

void ex16() {
  ch18::vector::OVector<int> vec {1, 2, 3, 4, 5};
  auto e = vec[3];
  vec.reserve(10);
  vec.push_back(10);
  vec.push_back(new int(133));
  vec.resize(8,111);
  auto ee = vec[5];
}

void ex15() {
  ch18::vector::Vector<std::string> s_vec {"1", "2", "3"};
  s_vec.reserve(4);
  s_vec.insert(&s_vec[1],std::string("insert1"));
  s_vec.insert(&s_vec[1],std::string("insert2"));


  ch18::vector::PVector<int> vec {1, 2, 3, 4, 5};
  vec.reserve(10);
  vec.push_back(10);
  vec.resize(8,111);
  auto e = vec[5];
}

void ex14() {
  list::SList<int> lst2;
  lst2.front();
  list::SList<int> lst {1, 2, 3,44,55,66};
  lst2.insert(0,lst2.begin());
  lst.insert(11,lst.at(0));
  lst.insert(111,lst.at(100));
  delete lst.erase(lst.begin().get_link()->next()).get_link();

  delete lst.erase(lst.begin()).get_link();
  delete lst.erase(lst.begin()).get_link();
  std::cout << lst.size() << std::endl;
  std::cout << lst2.size() << std::endl;

  std::cout << lst.at(0).operator*();

}

void ex13() {
  list::List_v2<int> lst;

  lst.push_front(3);
  lst.push_back(1);
  lst.push_back(33);
  auto el = lst.insert(13, lst.begin()+1);

  delete lst.erase(el).get_link();
  lst.pop_back();
  lst.pop_front();
  lst.pop_front();
  lst.pop_front();


}

void ex12() {
  list::List lst {1, 2 ,3, 2323, 5000 ,1, 0};

  auto res = high(lst.begin(), lst.end());//high_v2(lst.begin(), lst.end());
  std::cout << res.operator*();
}

void ex11() {
  std::list<int> lst {1,0,-10,12, 33, -1212};
  auto vec = copy_lst_vec(lst);
  auto sorted_vec = get_sorted_increasing(vec);



  for (const auto& el: sorted_vec ) {
    std::cout << el << ' ';
  }

}

void ex10() {
  const auto path =std::filesystem::path(PROJECT_SOURCE_DIR)
/ "data" / "document.txt";

  ch18::ex::File_handle file_handle {path};
  ch19::document::Document document;
  *file_handle.get_file() >> document;

  std::cout << "Count all words: " << document.count_all_words() << '\n';
  std::cout << "Count alpha words: " << document.count_alfa_words() << '\n';
  std::cout << "Count user-def whitespace words: "
  << document.count_custom_whitespace_words({'\n',' '}); //, '\t', 'i'});
}

void ex9() {
  const auto path =std::filesystem::path(PROJECT_SOURCE_DIR)
  / "data" / "document.txt";

  ch18::ex::File_handle file_handle {path};
  ch19::document::Document document;
  *file_handle.get_file() >> document;

  std::cout << "Count all words: " << document.count_all_words() << '\n';
  std::cout << "Count alpha words: " << document.count_alfa_words();
}

void ex8() {
  const auto path =std::filesystem::path(PROJECT_SOURCE_DIR)
  / "data" / "document.txt";

  ch18::ex::File_handle file_handle {path};
  ch19::document::Document document;
  *file_handle.get_file() >> document;

  std::cout << "Count chars: " << document.get_count_chars();
}

void ex7() {
  const auto path =std::filesystem::path(PROJECT_SOURCE_DIR)
    / "data" / "document.txt";

  ch18::ex::File_handle file_handle {path};

  auto vec_str = file_handle.get_separated_words_from_file();

  auto& lex_last = get_lexico_last_str(vec_str);

  std::cout << lex_last;


}


std::vector<double> get_from_jill() {
  std::vector<double> result;
  result.reserve(10);
  const auto path =
    std::filesystem::path(PROJECT_SOURCE_DIR) / "data" / "jill.txt";
  ch18::ex::File_handle file_handle {path};

  auto* file = file_handle.get_file();
  double temp = 0;

  while (*file >> temp)
    result.push_back(temp);

  return result;
}

double * get_from_jack(int &count) {
  count = 0;
  const auto path =
    std::filesystem::path(PROJECT_SOURCE_DIR) / "data" / "jack.txt";
  ch18::ex::File_handle file_handle {path};

  auto* file = file_handle.get_file();
  double temp;

  while (*file >> temp) ++count;

  file->clear();
  file->seekg(0);
  auto* array = new double[count];

  for (int i = 0; i < count; ++i) {
    *file >> temp; // for debug
    array[i] = temp;
  }

  return array;
}

}