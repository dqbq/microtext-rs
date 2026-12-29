/* DAM: Damped Adaptive Momentum. Adam x d_t,
   d_t = 1/(1+lambda*max(0,-rho_t)), rho = cos(g_t, m_{t-1}).
   Compares SGD-momentum, Adam, DAM on 3 problems. CSV out. */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_DIM 64
typedef struct { uint64_t s; int has_spare; double spare; } Rng;
static uint64_t rng_next(Rng *r){ uint64_t z=(r->s+=0x9E3779B97F4A7C15ULL);
  z=(z^(z>>30))*0xBF58476D1CE4E5B9ULL; z=(z^(z>>27))*0x94D049BB133111EBULL;
  return z^(z>>31); }
static double rng_uniform(Rng *r){ return (rng_next(r)>>11)*(1.0/9007199254740992.0); }
static double rng_gauss(Rng *r){ if(r->has_spare){r->has_spare=0;return r->spare;}
  double u,v,s; do{ u=2*rng_uniform(r)-1; v=2*rng_uniform(r)-1; s=u*u+v*v; }
  while(s>=1||s==0); double m=sqrt(-2*log(s)/s); r->spare=v*m; r->has_spare=1; return u*m; }
typedef enum { PROB_QUADRATIC, PROB_ROSENBROCK, PROB_NOISY_QUAD } ProblemId;
typedef struct { ProblemId id; const char *name; int dim; double x0;
  double threshold; int max_steps; double eta; double eta_sgd; } Problem;
static double problem_eval(const Problem *p, const double *x, double *grad, Rng *rng){
  double f=0; int n=p->dim;
  if(p->id==PROB_QUADRATIC){ for(int i=0;i<n;i++){ double a=pow(10.0,3.0*i/(n-1));
    f+=a*x[i]*x[i]; if(grad) grad[i]=2*a*x[i]; } }
  else if(p->id==PROB_NOISY_QUAD){ for(int i=0;i<n;i++){ f+=0.5*x[i]*x[i];
    if(grad) grad[i]=x[i]+(rng?0.1*rng_gauss(rng):0); } }
  else { for(int i=0;i<n-1;i++){ double d=x[i+1]-x[i]*x[i];
      f+=100*d*d+(1-x[i])*(1-x[i]); }
    if(grad){ for(int i=0;i<n;i++) grad[i]=0;
      for(int i=0;i<n-1;i++){ double d=x[i+1]-x[i]*x[i];
        grad[i]+=-400*x[i]*d-2*(1-x[i]); grad[i+1]+=200*d; } } }
  return f; }
typedef enum { OPT_SGD, OPT_ADAM, OPT_DAM } OptimizerId;
typedef struct { OptimizerId id; double m[MAX_DIM]; double v[MAX_DIM]; long t; } Optimizer;
static void optimizer_step(Optimizer *o, double *x, const double *g, int dim, double eta){
  o->t++;
  if(o->id==OPT_SGD){ for(int i=0;i<dim;i++){ o->m[i]=0.9*o->m[i]+g[i];
      x[i]-=eta*o->m[i]; } return; }
  double d=1.0;
  if(o->id==OPT_DAM && o->t>1){ double dot=0,ng=0,nm=0;
    for(int i=0;i<dim;i++){ dot+=g[i]*o->m[i]; ng+=g[i]*g[i]; nm+=o->m[i]*o->m[i]; }
    double rho=dot/(sqrt(ng)*sqrt(nm)+1e-8);
    if(rho<0) d=1.0/(1.0+4.0*(-rho)); }
  double bc1=1-pow(0.9,(double)o->t), bc2=1-pow(0.999,(double)o->t);
  for(int i=0;i<dim;i++){ o->m[i]=0.9*o->m[i]+0.1*g[i];
    o->v[i]=0.999*o->v[i]+0.001*g[i]*g[i];
    double mh=o->m[i]/bc1, vh=o->v[i]/bc2;
    x[i]-=eta*d*mh/(sqrt(vh)+1e-8); } }
int main(void){
  Problem probs[]={
    {PROB_QUADRATIC,"quadratic",16,1.0,1e-8,5000,0.05,0.001},
    {PROB_ROSENBROCK,"rosenbrock",8,-1.0,1e-6,20000,0.01,0.001},
    {PROB_NOISY_QUAD,"noisy_quadratic",16,1.0,1e-3,5000,0.02,0.01}};
  struct { OptimizerId id; const char *name; } opts[]={
    {OPT_SGD,"sgd_momentum"},{OPT_ADAM,"adam"},{OPT_DAM,"dam"}};
  printf("problem,optimizer,final_loss,min_loss,steps_to_threshold,diverged\n");
  int dam_div=0;
  for(int pi=0;pi<3;pi++) for(int oi=0;oi<3;oi++){
    const Problem *p=&probs[pi]; double x[MAX_DIM],g[MAX_DIM];
    for(int i=0;i<p->dim;i++) x[i]=p->x0;
    Optimizer o; memset(&o,0,sizeof o); o.id=opts[oi].id;
    Rng rng={42,0,0};
    double eta = o.id==OPT_SGD ? p->eta_sgd : p->eta;
    double loss=problem_eval(p,x,NULL,NULL), min_loss=loss;
    long steps=-1; int diverged=0;
    for(int s=1;s<=p->max_steps;s++){
      problem_eval(p,x,g,p->id==PROB_NOISY_QUAD?&rng:NULL);
      optimizer_step(&o,x,g,p->dim,eta);
      loss=problem_eval(p,x,NULL,NULL);
      if(!isfinite(loss)||loss>1e12){ diverged=1; break; }
      if(loss<min_loss) min_loss=loss;
      if(steps<0 && loss<=p->threshold) steps=s;
    }
    if(o.id==OPT_DAM && diverged) dam_div++;
    printf("%s,%s,%.6e,%.6e,%ld,%d\n",p->name,opts[oi].name,loss,min_loss,steps,diverged);
  }
  fprintf(stderr,"dam_divergences=%d\n",dam_div);
  return dam_div?1:0;
}
