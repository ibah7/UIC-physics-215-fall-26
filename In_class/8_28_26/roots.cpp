#include <iostream>
#include <main>
using namespace std;

draw(double a, double b, double c)
{
    Quadratic= new TF1("Quadratic", (ax*x + b*x + c));
}

main ()
{


    double a;
    cout << "what is a: " << endl;
    cin >> a:
    double b;
    cout << "what is b: " << endl;
    cin >> b:
    double c;
    cout << "what is c: " << endl;
    cin >> c;

    double det = b * b - 4.0f * a * c

    if (det > 0)
    {
        double x_1 = (-b + sqrt(det)) / (2*a);
         double x_2 = (-b - sqrt(det)) / (2*a);
         cout << "your roots are " << x_1 << "and " << x_2 <<endl;
        draw(double a, double b, double c);
    }

    if (det == 0)
    {
         double x = (-b) / (2*a);
         cout << "your root is " << x << endl;
         draw(a,b,c);
    }

    if (det < 0)
    {
        cout << "imaginary roots" << endl;
    }
}