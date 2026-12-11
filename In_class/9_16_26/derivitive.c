/*
given an equation f(x) find the derivitive at a point x and get f'(x)

definition of a derivitive: lim h->0 (f(x+h)-f(x))/(x-h)


*/
double F(double x)
{
    return -9.8*x*x+5*x+100;

}

void derivitive()
{
    double x;
    double X_o =2;
    double h = 0.1;
    // equation f(x)
    cout << F(0)<< endl;
    double points[2];
    // take derivitive
    double slope = (F(X_o + h) - F(X_o))/(X_o - h);
    cout << slope; // need to .q after each run to clear memory
    // point slope: point (X_o,F(X_o))
    // y= slope(x-x_o)+F(X_o)
    
    //make canvas
    // plot f(x)
    // plot line with point slope form (derivitive is slope)
    // lable graph or smth

}