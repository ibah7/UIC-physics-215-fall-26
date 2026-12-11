

{

    double a;
    cout << "what is a: " << endl;
    cin >> a;
    double b;
    cout << "what is b: " << endl;
    cin >> b;
    double c;
    cout << "what is c: " << endl;
    cin >> c;

    double det = b * b - 4.0f * a * c;

    if (det > 0)
    {
        double x_1 = (-b + sqrt(det)) / (2*a);
         double x_2 = (-b - sqrt(det)) / (2*a);
         cout << "your roots are " << x_1 << "and " << x_2 <<endl; // works up till here 
        Quadratic= new TF1("Quadratic", (ax*x + b*x + c));
    }

    if (det == 0)
    {
         double x = (-b) / (2*a);
         cout << "your root is " << x << endl; // works till here
        Quadratic= new TF1("Quadratic", (ax*x + b*x + c));
    }

    if (det < 0)
    {
        cout << "imaginary roots" << endl; // works till here
        Quadratic= new TF1("Quadratic", (ax*x + b*x + c));
    }
}