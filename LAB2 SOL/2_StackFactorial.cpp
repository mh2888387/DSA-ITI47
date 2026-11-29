#include <iostream>
#include <sstream>
#include <stack>
#include <string>

void multiply(std::string& digits, int factor)
{
    // Multiply one decimal digit at a time, carrying to the left.
    long long carry = 0;
    for (auto digit = digits.rbegin(); digit != digits.rend(); ++digit)
    {
        carry += static_cast<long long>(*digit - '0') * factor;
        *digit = static_cast<char>('0' + carry % 10);
        carry /= 10;
    }

    if (carry > 0)
    {
        digits = std::to_string(carry) + digits;
    }
}

std::string factorial(int n)
{
    std::stack<int> factors;

    for (int factor = n; factor >= 2; --factor)
    {
        factors.push(factor);
    }

    std::string result = "1";
    while (!factors.empty())
    {
        multiply(result, factors.top());
        factors.pop();
    }

    return result;
}

int main()
{
    std::cout << "Enter a non-negative integer: ";
    std::string line;
    std::getline(std::cin, line);
    std::istringstream input(line);

    int n;
    char extra;
    if (!(input >> n) || n < 0 || (input >> extra))
    {
        std::cerr << "Please enter one non-negative integer.\n";
        return 1;
    }

    std::cout << n << "! = " << factorial(n) << '\n';
    return 0;
}
