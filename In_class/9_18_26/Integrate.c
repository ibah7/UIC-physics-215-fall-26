// integral calculator using mid point aproximation
// vizualization: TF1,Tgraph,Tline,Tbox,TText
double F(double x)
{
    return cos(x);
}

void Integrate()
{
    const int N=11; // steps 0-9 technicaly speaking this is N-1 steps because the 0 step is 1 but it works like this
    double a=0;//starting x
    double b=3.14159*0.5;// endign x
    double x;
    double delta_x = (b-a)/(N - 1); // width of each step


    //Midpoint aproximation
    double mid[N-1]; // height of midpoint aproximation (N-1 steps between N points)
    double A_m[N-1]; // Area of each midpoint step
    
    
    // store midpoint heights and areas in arrays
    double mid_area=0;
    for (int i=0; i < N - 1; i++)
    {
        mid[i]=(F(a + i*delta_x)+F(a + (i+1)*delta_x))/2;
    
        A_m[i]= mid[i]*delta_x;
        mid_area += A_m[i]; // add each area to total area
    }


    // print out midpoint heights and area
     cout << "mid height = <";
    for (int i=0; i < N - 1; i++)
    {
        cout  << mid[i] << ", ";
    }
    cout << ">" << endl;
    cout << " Area: " << mid_area << endl << endl;


    //trapezoid aproximation
    double trap[N+1]; // height of trapezoid aproximation (N+1 points used to make N trapezoids)
    double A_t[N]; // area of each trapezoid step

     // calculate the heights of the trapezoids and areas of each trapezoid
    trap[0]=F(a); // first height is f(a)
    for (int i=1; i < N; i++) 
    {
        trap[i] = F(a + (i-1)*delta_x + delta_x/2); // height of trapezoid is f(x)
       
    }
    trap[N] = F(b);

    //Print out trapezoid heights as vector
     cout << "trap height = <";
    for (int i=0; i < N+1; i++)
    {
        cout  << trap[i] << ", ";
    }
    cout << ">" << endl;

    // calculate the areas of N-1 trapezoids and add to total area
    double trap_area = 0;
    A_t[0] = trap[0]*(0.5*delta_x) + 0.5*(trap[1]-trap[0])*(0.5*delta_x);
    trap_area += A_t[0];
    for (int i=1; i < N-1; i++) 
    {
       
        A_t[i] = trap[i]*delta_x + 0.5*(trap[i+1]-trap[i])*delta_x; // area of rectangle + area of triangle;
        trap_area += A_t[i]; // add each area to total area
    }
    A_t[N-1] = trap[N-1]*(0.5*delta_x) + 0.5*(trap[N]-trap[N-1])*(0.5*delta_x);
    trap_area += A_t[N-1];
    cout << " Area: " << trap_area << endl;
        
    //simpson's rule aproximation
   
    // 1/3(cos(2pi(x-1))+3) ossolates between 2/3 and 4/3

    // first & last case 1/3 * delta x
    // odd amount of steps of N 1/3(cos(2pi(i-1))+3) (i=1 to i=N-1)
    

        //simpson's rule aproximation
   
    // 1/3(cos(2pi(x-1))+3) ossolates between 2/3 and 4/3

    // first & last case 1/3 * delta x
    // odd amount of steps of N 1/3(cos(2pi(i-1))+3) (i=1 to i=N-1)
    

    double dx= (b-a)/2;
    // x(i)= a+i*dx

    double simp[N]; // weights of simpson's aproximation
    double A_s[N]; // area of each simpson step

    //first case
    simp[0]=(1.0/3)*delta_x;
    
    // calculate the oscillating weights between 4/3 and 2/3
    for (int i=1; i < N-1; i++)
    {
        if (i%2 == 1)
        {
            simp[i]=(4.0/3)*delta_x;
        }
        else
        {
            simp[i]=(2.0/3)*delta_x;
        }
    }

    //last case
    simp[N-1]=(1.0/3)*delta_x;

    // calculate the areas and add to total area
    double simp_area = 0;
    for (int i=0; i < N; i++)
    {
        A_s[i]=F(a+i*delta_x)*simp[i];
        simp_area += A_s[i];
    }

    //Print out simpson weights as vector
    cout << "simpson weights = <";
    for (int i=0; i < N; i++)
    {
        cout << simp[i] << ", ";
    }
    cout << ">" << endl;

    cout << " Area: " << simp_area << endl << endl;


    //visualization

TCanvas *c1 = new TCanvas("c1","Integration Methods",1200,800);
c1->Divide(2,2);

//Midpoint graph
c1->cd(1);

TF1 *f1 = new TF1("f1","cos(x)",a,b);
f1->Draw();

for (int i=0; i < N-1; i++)
{
    TBox *box = new TBox(a+i*delta_x,0,a+(i+1)*delta_x,mid[i]);
    box->SetFillStyle(0);
    box->Draw();
}

TText *t1 = new TText(0.2,0.9,"Integration with Midpoint Method");
t1->Draw();

//Trapezoid graph
c1->cd(2);

TF1 *f2 = new TF1("f2","cos(x)",a,b);
f2->Draw();

for (int i=0; i < N; i++)
{
    TLine *L1 = new TLine(a+i*delta_x,0,a+i*delta_x,trap[i]);
    L1->Draw();
}

TText *t2 = new TText(0.2,0.9,"Integration with Trapezoid Method");
t2->Draw();

//Simpson graph
c1->cd(3);

TF1 *f3 = new TF1("f3","cos(x)",a,b);
f3->Draw();

for (int i=0; i < N; i++)
{
    TLine *L2 = new TLine(a+i*delta_x,0,a+i*delta_x,F(a+i*delta_x));
    L2->Draw();
}

TText *t3 = new TText(0.2,0.9,"Integration with Simpson Method");
t3->Draw();

//Error graph
c1->cd(4);

double exact = 1;

double mid_error = mid_area-exact;
double trap_error = trap_area-exact;
double simp_error = simp_area-exact;

double x_error[3] = {1,2,3};
double y_error[3] = {mid_error,trap_error,simp_error};

TGraph *error_graph = new TGraph(3,x_error,y_error);
error_graph->SetTitle("Integration Error");
error_graph->GetXaxis()->SetTitle("Method");
error_graph->GetYaxis()->SetTitle("Approximation - Exact");

error_graph->SetMarkerStyle(20);
error_graph->SetMarkerSize(1);
error_graph->SetMarkerColor(2);

error_graph->Draw("AP");

TLine *zero = new TLine(0,0,4,0);
zero->SetLineStyle(2);
zero->Draw();
}