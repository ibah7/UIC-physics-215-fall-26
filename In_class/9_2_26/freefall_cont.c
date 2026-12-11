
/*	const int n=10; // steps
	const int v0= 5; // initial velocity
	const double g= -9.8; // gravity

int t[10]= {0,1,2,3,4,5,6,7,8,9}; //time as an array.x
	double v[10]; // empty array with 10 spaces

	for (int j = 0; j < n; j++)
	{
		//cout<<j<<endl;
		
		v[j]= v0 + g*t[j];
		cout <<" at time " << t[j] << "the velocity is " << v[j] << endl;
	}

    odd code
*/

/*

goal: have a object with initial height and velocity and find where it lands approximating
using squeeze method

*/
double getY(double t, double h, double v, double g) //t is parameterized so getY(9,h,v,g)  returns the height at time 9
{
    return (g/2)*t*t + v*t + h;
}

{
    double h=100;
    double v=50;
    double g = -9.8; //meters per second
    double a=(g/2), b=v, c=h; // coefficients for the quadratic function

    double det = b * b - 4.0f * a * c;

    double t_max = (h + v)/(-1*g); // aproximation not calculation

    if (det > 0)
    {
        double x_1 = (-b + sqrt(det)) / (2*a);
        double x_2 = (-b - sqrt(det)) / (2*a);
         cout << "your roots are " << x_1 << " and " << x_2 <<endl; // works up till here 
    }
    else 
    {
        cout << "invalid function";
        return 0;
    }
    
        TF1* Quadratic= new TF1("Quadratic", "[0]*x*x + [1]*x + [2]");
        Quadratic->SetRange(0, t_max); // set the range of the graph
        Quadratic->SetParameters(a, b, c); // set the coefficients for the quadratic function
        Quadratic->Draw();
        TLine* line = new TLine(0, 0, t_max, 0); // draw a line from (0,0) to (t_max,0)
        line->Draw("same");

/*
        // left end point is positive y, right end point is negative y
        // get end points, take average x value then find y(average_x)
        // if y (average_x)) is close to 0, then the average_x is the approximate time when the object lands
        // if the y value is not close to 0, then if y(average_x) is positive,
         move the left end point to the average_x, if negative, move the right end point to the average_x

*/

    double t_high= 0; //start of the interval for the squeeze method, will change
    double t_low = t_max; // end of the interval for the squeeze method, will change
    double t_mid = (t_high + t_low)/2.0; // midpoint of the interval for the squeeze method
    double y_mid = getY(t_mid, h, v, g); // height at the first midpoint of the interval

        TMarker* solutionMarker = new TMarker();
    solutionMarker->SetMarkerStyle(29);
    solutionMarker->SetMarkerSize(1.5);
    solutionMarker->SetMarkerColor(kGreen+2);
     // KEY / LEGEND
    TLegend* legend = new TLegend(0.55, 0.15, 0.85, 0.35);

    legend->AddEntry(Quadratic, "my function", "l");

    TMarker* graphKey = new TMarker(0, 0, 21);
    graphKey->SetMarkerColor(kBlue);
    legend->AddEntry(graphKey, "my graph", "p");

    legend->AddEntry(solutionMarker, "my solution", "p");

    legend->Draw();

    // plot the first midpoint
    TMarker* marker1 = new TMarker(t_mid, y_mid, 21);
    marker1->SetMarkerColor(kRed);
    marker1->Draw("same");
    TLine* line1 = new TLine(t_mid, y_mid, t_mid, 0);
    line1->SetLineColor(kRed);
    line1->Draw("same");


    // code my be drawing under graph
    while (true)
    {
        t_mid = (t_high + t_low)/2.0; // updates
        y_mid = getY(t_mid, h, v, g); // updates

        if (y_mid > -h*0.01 && y_mid < h* 0.01)
        {
            // the object is close to the ground

            solutionMarker->SetX(t_mid);
            solutionMarker->SetY(y_mid);
            solutionMarker->Draw("same");

            cout << "The object lands at approximately "
                 << t_mid << " seconds" << endl;

            break;

        }
        else 
        {
            if (y_mid > 0)
            {
                // replace top of the interval
                t_high = t_mid; // move the high end of the interval to the midpoint
                TMarker* marker2 = new TMarker(t_high, y_mid, 21);
                marker2->SetMarkerColor(kBlue);
                marker2->Draw("same");
                TLine* line2 = new TLine(t_high, y_mid, t_high, 0);
                line2->SetLineColor(kBlue);
                line2->Draw("same");
            }
            else
            {
                // replace bottom of the interval with the midpoint of the current interval
                t_low = t_mid; // move the low end of the interval to the midpoint
                TMarker* marker3 = new TMarker(t_low, y_mid, 21);
                marker3->SetMarkerColor(kBlue);
                marker3->Draw("same");
                TLine* line3 = new TLine(t_low, y_mid, t_low, 0);
                line3->SetLineColor(kBlue);
                line3->Draw("same");
            }
        
        }

        // works (kind of). Need to keep all my points and not loose old points 
        
    

    }
}
