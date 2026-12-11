// integral calculator using mid point aproximation
// vizualization: TF1,Tgraph,Tline,Tbox,TText
double F(double x)
{
    return sin(x);
}

void Intagrate()
{
    const int N=3; // steps 0-3 technicaly speaking this is N-1 steps because the 0 step is 1 but it works like this
    double a=0;//starting x
    double b=3.14159;// endign x
    double x;
    double delta_x = (b-a)/(N); // width of each step
    //double h = (f(x)+f(x+delta_a))/2;
    double mid[N]; // height of midpoint aproximation
    double A_m[N]; // Area of each midpoint step
    double trap[N]; // height of trapezoid aproximation
    double A_t[N]; // area of each trapezoid step
    
    // store midpoint heights and areas in arrays
    double mid_area=0;
    for (int i=0; i < N; i++)
    {
        mid[i]=(F(i*delta_x)+F(i*delta_x + delta_x))/2;
       // cout << mid[i]<< endl;
        A_m[i]= mid[i]*delta_x;
        mid_area+=A_m[i]; // add each area to total area
    }

    // first trap and last trap are special cases because they are only half trapezoids
    trap[0]=F(a); // first height is f(a)
    trap[1]=F(a+delta_x); // second height is f(a+delta_x)
    double trap_area=F(a)*0.5*delta_x + (F(a+delta_x)-F(a))*0.5*delta_x;
    for (int i=2; i < N-1; i++) // start from i=2 because 0 and 1 are already stored so I can use N-1 at the start of the loop
    {
        trap[i]=F(i*delta_x + a); // height of trapezoid is f(x)
        A_t[i]= trap[i-1]*delta_x +0.5*(trap[i]-trap[i-1])*delta_x; // area of rectangle + area of triangle;
        trap_area+=A_t[i]; // add each area to total area
        cout << "trap height[" << i << "]: " << trap[i] << " Area: " << A_t[i] << endl;
    }
     A_t[N]= trap[N-1]*(0.5*delta_x) +0.5*(trap[N]-trap[N-1])*(0.5*delta_x); // final step (N-1) - N area is 1/2delta_x apart;
     trap_area+=A_t[N];
     cout << "trap height[" << N << "]: " << trap[N] << " Area: " << A_t[N] << endl;
    
    // create box style graph
    /*
    TH1D* hist1 = new TH1D("hist1","Integral", N, a, b); // name, title, number of bins, min, max
    for (int i = 0; i < N; i++)
    {
        hist1->Fill(i*delta_x + delta_x/2, h[i]);
    }

     TF1* equation= new TF1("equation", "sin(x)", a, b); // create a function to plot the quadratic function
        equation->SetRange(a, b); // set the range of the graph
        equation->Draw();
        TLine* line = new TLine(a, 0, b, 0); // draw a line from (a,0) to (b,0)
        line->Draw("same");
        */

}   