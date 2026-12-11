{
	const int n=10; // steps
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
}

// code works