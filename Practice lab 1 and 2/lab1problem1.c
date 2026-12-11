/*

// lab 1: practice lab

// problem 1: consider a quadratic equation in th eform: ax^2 +bx+c=0
- Create a set of equidistant points between some limits obeying that equation. Vuisualize these points (TGraph) and the equation (TF1)
- add vertical lines connecting each of the calculated points wit the x-axis to reproduce the figure below
- make your code solve the equation for the arbitrary constants a, b c, implementing handling of  speciel cases


*/


double graphFunction(double a, double b, double c, const int N, double *x_val, double *y_val) // * is a pointer, don't pass whole array
{
    
    
    TF1* Quadratic= new TF1("Quadratic", "([0]*x*x + [1]*x + [2])", -15, 15);
    Quadratic-> SetParameter(0,a);
    Quadratic-> SetParameter(1,b);
    Quadratic-> SetParameter(2,c);

    TGraph* gr1 = new TGraph (N,x_val,y_val);

    gr1->SetMarkerStyle(20);
    gr1->SetMarkerSize(1.0);

    gr1->Draw("AP");
    Quadratic->Draw("l same");
    for (int j = 0; j < N; j++)
    {
        TLine* line = new TLine(x_val[j], 0, x_val[j], y_val[j]);
        line->Draw("l same");
    }


    return 0;
}

double lab1problem1()
{
    // this is my quardatic example code from lecture on 8/28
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

    // create array for steps and x values
    int N = 9; // amount of points
    double delta_x = 2.5;// step size
    double x_not = -10; // where graph starts from
    double x_val[N];
    double y_val[N];
    

    // create loop that stores x and y values of each point in an array
    for (int j = 0; j < N; j++)
     {
        x_val[j] = x_not + delta_x * j;
        y_val[j] = a*x_val[j] * x_val[j] + b * x_val[j] + c;
        cout << x_val[j] << ", " << y_val[j] << endl;
     } // works up to here

 
    //graph the function
    if (det > 0)
    {
        double x_1 = (-b + sqrt(det)) / (2*a);
         double x_2 = (-b - sqrt(det)) / (2*a);
         cout << "your roots are " << x_1 << " and " << x_2 <<endl; // works up till here 
       
    }

    if (det == 0)
    {
         double x_single = (-b) / (2*a);
         cout << "your root is " << x_single << endl; // works till here
     
    }

    if (det < 0)
    {
        cout << "imaginary roots" << endl; // works till here
        
    }
    //works untill here

   // graph the points on the fuction
    graphFunction(a,b,c, N, x_val, y_val);

 

    // graph the lines
 
    return 0;
}