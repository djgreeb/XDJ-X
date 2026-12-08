/////////////////////////////////////////////////////////////////////////////////////////////////
// 	BEAT FX processing
//	product: XDJ-X mixer assy
//
//
//
//
//	Author: Anatska Andrei
//
/////////////////////////////////////////////////////////////////////////////////////////////////

__attribute__((section(".RamFunc")))	
void BFX_DELAY(float *l, float *r)
	{
	BFXTMP[0] = EFFATT*RINGBUF[0][rngaddr];	
	BFXTMP[1] = EFFATT*RINGBUF[1][rngaddr];	
	RINGBUF[0][rngaddr] = ANTICLIP((*l)/2);
	RINGBUF[1][rngaddr] = ANTICLIP((*r)/2);		
	*l = ORIGATT*(*l) + BFXTMP[0];
	*r = ORIGATT*(*r) + BFXTMP[1];
	};

__attribute__((section(".RamFunc")))	
void BFX_ECHO(float *l, float *r)
	{
	BFXTMP[0] = ORIGATT*(*l);
	BFXTMP[1] = ORIGATT*(*r);	
	*l+= 1.3f*RINGBUF[0][rngaddr];	
	*r+= 1.3f*RINGBUF[1][rngaddr];	
	BFXTMP[0]+= EFFATT*RINGBUF[0][rngaddr];
	BFXTMP[1]+= EFFATT*RINGBUF[1][rngaddr];		
	RINGBUF[0][rngaddr] = ANTICLIP((*l)/2);
	RINGBUF[1][rngaddr] = ANTICLIP((*r)/2);				
	*l = BFXTMP[0]; 	
	*r = BFXTMP[1];		
	};
	
__attribute__((section(".RamFunc")))	
void BFX_REVERB(float *l, float *r)
	{
	};	

__attribute__((section(".RamFunc")))	
void BFX_TRANS(float *l, float *r)
	{
	(*l)*= ORIGATT;
	(*r)*= ORIGATT;
	};

__attribute__((section(".RamFunc")))	
void BFX_FLANGER(float *l, float *r)
	{
	BFXTMP[0] = ORIGATT*(*l);
	BFXTMP[1] = ORIGATT*(*r);	
	*l+= 1.7f*RINGBUF[0][rngaddr];	
	*r+= 1.7f*RINGBUF[1][rngaddr];	
	BFXTMP[0]+= EFFATT*RINGBUF[0][rngaddr];
	BFXTMP[1]+= EFFATT*RINGBUF[1][rngaddr];		
	RINGBUF[0][rngaddr] = ANTICLIP((*l)/2);
	RINGBUF[1][rngaddr] = ANTICLIP((*r)/2);				
	*l = BFXTMP[0]; 	
	*r = BFXTMP[1];
	};
	
__attribute__((section(".RamFunc")))	
void BFX_SLIPROLL(float *l, float *r)
	{
	};	
	
__attribute__((section(".RamFunc")))	
void BFX_ROLL(float *l, float *r)
	{
	};
	
__attribute__((section(".RamFunc")))	
void BFX_VINYLBRAKE(float *l, float *r)
	{
	};	
	
__attribute__((section(".RamFunc")))	
void BFX_NULL(float *l, float *r)
	{
	};

typedef void (*BFX_PRC)(float*, float*);
volatile BFX_PRC BFX_MASTER __attribute__((section(".dtcm_data"))) = BFX_NULL;
volatile BFX_PRC BFX_CH0 __attribute__((section(".dtcm_data"))) = BFX_NULL;
volatile BFX_PRC BFX_CH1 __attribute__((section(".dtcm_data"))) = BFX_NULL;
	
///////////////////////////////////////////////
//
//	Beat FX assign channel and selector fx
//	
void BFX_ASSIGN_and_SELECT(void)
	{
	BFX_MASTER = BFX_NULL;	
	BFX_CH0 = BFX_NULL;		
	BFX_CH1 = BFX_NULL;		
		
	if(CHSEL==0)
		{
		if(BFXn==0)
			{
			BFX_CH0 = BFX_DELAY;		
			}			
		else if(BFXn==1)
			{
			BFX_CH0 = BFX_ECHO;		
			}	
		else if(BFXn==2)
			{
			BFX_CH0 = BFX_REVERB;		
			}	
		else if(BFXn==3)
			{
			BFX_CH0 = BFX_TRANS;		
			}
		else if(BFXn==4)
			{
			BFX_CH0 = BFX_FLANGER;		
			}			
		else if(BFXn==5)
			{
			BFX_CH0 = BFX_SLIPROLL;		
			}		
		else if(BFXn==6)
			{
			BFX_CH0 = BFX_ROLL;		
			}	
		else if(BFXn==7)
			{
			BFX_CH0 = BFX_VINYLBRAKE;		
			}	
		}		
	else if(CHSEL==1)
		{
		if(BFXn==0)
			{
			BFX_CH1 = BFX_DELAY;		
			}			
		else if(BFXn==1)
			{
			BFX_CH1 = BFX_ECHO;		
			}	
		else if(BFXn==2)
			{
			BFX_CH1 = BFX_REVERB;		
			}	
		else if(BFXn==3)
			{
			BFX_CH1 = BFX_TRANS;		
			}
		else if(BFXn==4)
			{
			BFX_CH1 = BFX_FLANGER;		
			}			
		else if(BFXn==5)
			{
			BFX_CH1 = BFX_SLIPROLL;		
			}		
		else if(BFXn==6)
			{
			BFX_CH1 = BFX_ROLL;		
			}	
		else if(BFXn==7)
			{
			BFX_CH1 = BFX_VINYLBRAKE;		
			}	
		}
	else if(CHSEL==2)	
		{
		if(BFXn==0)
			{
			BFX_MASTER = BFX_DELAY;		
			}			
		else if(BFXn==1)
			{
			BFX_MASTER = BFX_ECHO;		
			}	
		else if(BFXn==2)
			{
			BFX_MASTER = BFX_REVERB;		
			}	
		else if(BFXn==3)
			{
			BFX_MASTER = BFX_TRANS;		
			}
		else if(BFXn==4)
			{
			BFX_MASTER = BFX_FLANGER;		
			}			
		else if(BFXn==5)
			{
			BFX_MASTER = BFX_SLIPROLL;		
			}		
		else if(BFXn==6)
			{
			BFX_MASTER = BFX_ROLL;		
			}	
		else if(BFXn==7)
			{
			BFX_MASTER = BFX_VINYLBRAKE;		
			}		
		}
	};	
	
	
	
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



