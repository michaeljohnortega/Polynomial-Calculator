/**
  MICHAEL JOHN ORTEGA
  ENGG 31-AB
  PROJECT 3: Polynomials
  Started: October 27, 2024
**/

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#include "polynomials.h"

using namespace std;

polynomial::polynomial()
{
  degree = 0.0;
  coefficients = vector<double>();
}

polynomial& polynomial::operator=(const polynomial& p)
{
  degree = p.degree;
  coefficients = p.coefficients;
  return *this;
}

polynomial polynomial::operator+(const polynomial& p) const
{
  int size_of_p = coefficients.size();
  int size_of_q = p.coefficients.size();
  int new_size = max(size_of_p, size_of_q);
  polynomial pol;
  pol.coefficients.resize(new_size, 0);

  for(int i = 0; i < pol.coefficients.size(); i++)
  {
    if(i < size_of_p)
    {
      pol.coefficients[i] += coefficients[i];
    }
   
    if(i < size_of_q)
    {
      pol.coefficients[i] += p.coefficients[i];
    }
  }
  return pol;
}

polynomial polynomial::operator-(const polynomial& p) const
{
  int size_of_p = coefficients.size();
  int size_of_q = p.coefficients.size();
  int new_size = max(size_of_p, size_of_q);
  polynomial pol;
  pol.coefficients.resize(new_size, 0.0);

  for(int i = 0; i < pol.coefficients.size(); i++)
  {
    if(i < size_of_p)
    {
      pol.coefficients[i] += coefficients[i];
    }

    if(i < size_of_q)
    {
      pol.coefficients[i] -= p.coefficients[i];
    }
  }

  return pol;
}

polynomial polynomial::operator*(const polynomial& p) const
{
  int size_of_p = coefficients.size();
  int size_of_q = p.coefficients.size();
  int new_size = size_of_q + size_of_p;
  polynomial pol;
  pol.coefficients.resize(new_size, 0);

  for(int i = 0; i < size_of_p; i++)
  {
    for(int j = 0; j < size_of_q; j++)
    {
      pol.coefficients[i+j] += coefficients[i] * p.coefficients[j];
    }
  }
  return pol;
}

polynomial polynomial::operator/(const polynomial& p) const
{
  polynomial pol_quotient;
  polynomial pol_remainder = *this;
  int divisor_degree = p.coefficients.size() - 1;

  pol_quotient.coefficients.resize(pol_remainder.coefficients.size() 
    - p.coefficients.size() + 1, 0);

  while (!pol_remainder.coefficients.empty() && 
    pol_remainder.coefficients.size() - 1 >= divisor_degree) 
  {
    while (!pol_remainder.coefficients.empty() &&
      pol_remainder.coefficients[pol_remainder.coefficients.size()
        - 1] == 0)
    {
      pol_remainder.coefficients.resize(pol_remainder.coefficients.
        size() - 1);
    }

    int dividend_degree = pol_remainder.coefficients.size() - 1;

    if (dividend_degree < divisor_degree) 
    {
      break;
    }

    double leading_coefficient = pol_remainder.coefficients.back()
      / p.coefficients.back();
    int degree_difference = dividend_degree - divisor_degree;

    pol_quotient.coefficients[degree_difference] = 
      leading_coefficient;

    for (int i = 0; i <= divisor_degree; i++) 
    {
      pol_remainder.coefficients[degree_difference + i] -= 
        leading_coefficient * p.coefficients[i];
    }
  }
  return pol_quotient;
}

polynomial polynomial::operator%(const polynomial& p) const
{
  polynomial pol_quotient;
  polynomial pol_remainder = *this;
  int divisor_degree = p.coefficients.size() - 1;

  pol_quotient.coefficients.resize(pol_remainder.coefficients.size() 
    - p.coefficients.size() + 1, 0);

  while (!pol_remainder.coefficients.empty() && 
    pol_remainder.coefficients.size() - 1 >= divisor_degree) 
  {
    while (!pol_remainder.coefficients.empty() &&
      pol_remainder.coefficients[pol_remainder.coefficients.size()
        - 1] == 0)
    {
      pol_remainder.coefficients.resize(pol_remainder.coefficients.
        size() - 1);
    }

    int dividend_degree = pol_remainder.coefficients.size() - 1;

    if (dividend_degree < divisor_degree) 
    {
      break;
    }

    double leading_coefficient = pol_remainder.coefficients.back()
      / p.coefficients.back();
    int degree_difference = dividend_degree - divisor_degree;

    pol_quotient.coefficients[degree_difference] = 
      leading_coefficient;

    for (int i = 0; i <= divisor_degree; i++) 
    {
      pol_remainder.coefficients[degree_difference + i] -= 
        leading_coefficient * p.coefficients[i];
    }
  }
    return pol_remainder;
}

ostream& operator <<(ostream& out, const polynomial& p)
{
  if(p.coefficients.empty()) 
  {
    out << "0";
    return out;
  }

  for(int i = p.coefficients.size() - 1; i >= 0; i--) 
  {
    if(p.coefficients[i] != 0)
    {
      if(i != p.coefficients.size() - 1 && p.coefficients[i] > 0) 
      {
        out << " + ";
      }
      else if(p.coefficients[i] < 0)
      {
        out << " - ";
      }

      if(i == 0 || abs(p.coefficients[i]) != 1) 
      {
        out << abs(p.coefficients[i]);
      }

      if(i > 0)
      {
        out << "x";

        if(i > 1)
        {
          out << "^" << i;
        }
      }
    }
  }
  return out;
}

void polynomial::import_polynomial(const string& file_name)
{
  ifstream polynomials;
  string line;
  string optional_comments;
  double polynomial_coefficients = 0.0;

  polynomials.open(file_name.c_str());

  if(!polynomials.is_open())
  {
    cout << "Error!" << endl;
    return;
  }

  getline(polynomials, line);
  getline(polynomials, line);
  stringstream ss(line);
  ss >> degree;

  for(int i = 0; i < degree + 1; i++)
  {
    if(getline(polynomials, line))
    {
      stringstream ss(line);
 
      ss >> polynomial_coefficients >> optional_comments;
      coefficients.push_back(polynomial_coefficients);
    }
  }
  polynomials.close();
}

void polynomial::application()
{
  polynomial p;
  polynomial q;

  char polynomial_name;
  string name_of_file;
  bool p_extracted = false;
  bool q_extracted = false;

  do
  {
    cout << "\nPlease enter the name of the polynomial ('p' or 'q'),"
      " followed by a valid file name." << endl;
    cin >> polynomial_name >> name_of_file;
  
    if(polynomial_name == 'p' || polynomial_name == 'P')
    {
      p.import_polynomial(name_of_file);
      p_extracted = true;
    }
    else if(polynomial_name == 'q' || polynomial_name == 'Q')
    {
      q.import_polynomial(name_of_file);
      q_extracted = true;
    }
    else
    {
      cout << "\nPlease enter only 'p' or 'q', followed by"
        " a valid file name." << endl;
    }
  }
  while(!(p_extracted && q_extracted));

  cout << "\n";

  polynomial add;
  add = p + q;
  cout << "(" << p << ") + (" << q << ") = " << add << endl;

  polynomial subtract;
  subtract = p - q;
  cout << "(" << p << ") - (" << q << ") = " << subtract << endl;

  polynomial multiply;
  multiply = p * q;
  cout << "(" << p << ") * (" << q << ") = " << multiply << endl;

  polynomial divide;
  divide = p / q;
  cout << "(" << p << ") / (" << q << ") = " << divide << endl;

  polynomial remainder;
  remainder = p % q;
  cout << "The remainder is: " << remainder << endl;

  cout << "\n";
}