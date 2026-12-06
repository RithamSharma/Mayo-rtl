"""Build reproducible charts from raw RTL CSVs and optional routed Vivado metrics."""
from pathlib import Path
import csv
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
root=Path(__file__).resolve().parents[1]
reports=root/'reports'; dest=root/'benchmarks'; dest.mkdir(exist_ok=True)
# Actual elaboration parameters; each row differs from the default in the named knob.
specs={'fast':(64,8,2,1,1,0,4,1,1,1,0)}
def variant(name,**kwargs):
    keys=['lanes','cols','aes_cores','pipeline','shared_keys','triangular','fifo_depth','counters','shared','fused','prefetch']
    p=dict(zip(keys,specs['fast']));p.update(kwargs);specs[name]=tuple(p[k] for k in keys)
for l in (1,2,4,8,16,32):variant(f'lane{l}',lanes=l)
for c in (1,2,4):variant(f'col{c}',cols=c)
variant('dual_iter',pipeline=0);variant('single_iter',aes_cores=1,pipeline=0)
variant('single_pipe',aes_cores=1);variant('single_prefetch',aes_cores=1,prefetch=1)
variant('duplicate_keys',shared_keys=0);variant('triangular',triangular=1)
variant('tri_narrow',triangular=1,lanes=16,cols=2);variant('fifo1',fifo_depth=1)
variant('no_shared',shared=0);variant('no_fused',fused=0)
variant('plain_arithmetic',shared=0,fused=0);variant('no_counters',counters=0)
keys=['lanes','cols','aes_cores','pipeline','shared_keys','triangular','fifo_depth','counters','shared','fused','prefetch']
out=[]
for name,ps in specs.items():
    path=reports/(name+'.csv'); log=reports/(name+'.log')
    if not path.exists() or not log.exists() or not log.read_text().startswith('PASS'):continue
    rows=list(csv.DictReader(path.open()))
    if not rows:continue
    nums={k:int(v) for k,v in rows[0].items() if k!='case'}
    assert all(all(int(r[k])==v for k,v in nums.items()) for r in rows),name
    cycles=nums['done_cycles']-58
    if nums['cycles']:assert nums['cycles']==cycles
    rec=dict(variant=name,**dict(zip(keys,ps)),tests=len(rows),**nums)
    rec.update(elapsed_cycles=cycles,scrub_cycles=58,serialization_cycles=1192+(0 if rec['prefetch'] else 72),time_us_if_100MHz=cycles/100,keys_per_s_if_100MHz=1e8/nums['done_cycles'],C_bytes=1152 if rec['triangular'] else 2048,B_bytes=256)
    for k in ('lut','logic_lut','mem_lut','ff','bram18','bram36','dsp','bram36eq','wns_ns','whs_ns','fmax_est_mhz','lut_cycles','ff_cycles','bram36eq_cycles'):rec[k]=''
    vp=reports/'vivado'/name/'metrics.csv'
    if vp.exists():
        v=next(csv.DictReader(vp.open()))
        for k in ('lut','logic_lut','mem_lut','ff','bram18','bram36','dsp','wns_ns','whs_ns','fmax_est_mhz'):rec[k]=v.get(k,'')
        if rec['lut']:rec['lut_cycles']=float(rec['lut'])*cycles
        if rec['ff']:rec['ff_cycles']=float(rec['ff'])*cycles
        if rec['bram18'] and rec['bram36']:
            rec['bram36eq']=float(rec['bram18'])/2+float(rec['bram36'])
            rec['bram36eq_cycles']=rec['bram36eq']*cycles
    out.append(rec)
with (dest/'measured.csv').open('w') as f:
    w=csv.DictWriter(f,fieldnames=out[0].keys());w.writeheader();w.writerows(out)
r={x['variant']:x for x in out}
plt.rcParams.update({'figure.dpi':160,'axes.spines.top':False,'axes.spines.right':False})
def bars(labels,vals,title,filename,ylabel='Cycles'):
    fig,ax=plt.subplots(figsize=(8,4.6))
    ax.bar(labels,vals,color=['#168a6b' if v<5799 and ylabel=='Cycles' else '#6389af' for v in vals])
    for i,v in enumerate(vals):ax.text(i,v,f'{v:,.0f}',ha='center',va='bottom',fontsize=9)
    if ylabel=='Cycles':ax.axhline(5799,color='#b34747',linestyle='--',label='Paper: 5,799');ax.legend()
    ax.set_ylabel(ylabel);ax.set_title(title);ax.tick_params(axis='x',rotation=20);ax.margins(y=.15)
    fig.tight_layout();fig.savefig(dest/filename);plt.close(fig)
names=['single_iter','dual_iter','single_pipe','single_prefetch','triangular','fast']
bars(names,[r[n]['elapsed_cycles'] for n in names],'AES and memory architecture — RTL cycles','architecture_cycles.png')
fig,ax=plt.subplots(figsize=(8,4.6))
for prefix,geom in [('lane',[1,2,4,8,16,32,64]),('col',[1,2,4,8])]:
    vals=[r[prefix+str(x) if x!=geom[-1] else 'fast']['elapsed_cycles'] for x in geom]
    ax.plot(geom,vals,'o-',label='Polynomial lanes (8 columns)' if prefix=='lane' else 'Columns (64 lanes)')
ax.axhline(5799,color='#b34747',linestyle='--',label='Paper')
ax.set_xscale('log',base=2);ax.set_yscale('log');ax.set_xticks([1,2,4,8,16,32,64],labels=[1,2,4,8,16,32,64]);ax.set_xlabel('Parallelism');ax.set_ylabel('Elapsed cycles');ax.legend();fig.tight_layout();fig.savefig(dest/'parallelism_cycles.png');plt.close(fig)
bars(['Full B','Streamed B','Full C','Triangular C'],[14848,256,2048,1152],'Logical storage, not FPGA BRAM utilization','logical_memory.png','Bytes')
bars(['Baseline','Published','Dual pipeline','Single prefetch'],[102466,5799,r['fast']['elapsed_cycles'],r['single_prefetch']['elapsed_cycles']],'Complete KeyGen — cycle counts','comparison_cycles.png')
routed=[x for x in out if x['lut'] not in ('',None)]
if routed:
    for key,label in [('lut','Slice LUTs'),('lut_cycles','LUT × cycles'),('bram36eq','BRAM36 equivalents')]:
        rows=[x for x in routed if x[key]!='']
        if rows:bars([x['variant'] for x in rows],[float(x[key]) for x in rows],label,key+'.png',label)
    fig,ax=plt.subplots(figsize=(8,4.6))
    for x in routed:
        ax.scatter(float(x['lut']),x['elapsed_cycles']);ax.annotate(x['variant'],(float(x['lut']),x['elapsed_cycles']),fontsize=8)
    pareto=sorted([x for x in routed if not any(float(y['lut'])<=float(x['lut']) and y['elapsed_cycles']<=x['elapsed_cycles'] and (float(y['lut'])<float(x['lut']) or y['elapsed_cycles']<x['elapsed_cycles']) for y in routed)],key=lambda x:float(x['lut']))
    ax.plot([float(x['lut']) for x in pareto],[x['elapsed_cycles'] for x in pareto],color='green',label='Pareto frontier');ax.set_xlabel('Routed slice LUTs');ax.set_ylabel('RTL cycles');ax.legend();fig.tight_layout();fig.savefig(dest/'pareto.png');plt.close(fig)
print(f'{len(out)} tested configurations; {len(routed)} routed Vivado records (blank means unmeasured)')
