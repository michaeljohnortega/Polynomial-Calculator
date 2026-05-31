/**
  MICHAEL JOHN ORTEGA
  ENGG 31-AB
  PROJECT 3: Polynomials
  Started: October 27, 2024
**/

#ifndef POLYNOMIALS_H_INCLUDED
#define POLYNOMIALS_H_INCLUDED
#include <iostream>
#include <vector>

using namespace std;

class polynomial
{
  private:
    double degree;
    vector<double> coefficients;

  public:
    polynomial();
    polynomial& operator=(const polynomial& p);
    polynomial operator+(const polynomial& p) const;
    polynomial operator-(const polynomial& p) const;
    polynomial operator*(const polynomial& p) const;
    polynomial operator/(const polynomial& p) const;
    polynomial operator%(const polynomial& p) const;
    friend ostream& operator<<(ostream& out, const polynomial& p);
    void import_polynomial(const string& file_name);
    void application();
};

#endif // POLYNOMIALS_H_INCLUDED