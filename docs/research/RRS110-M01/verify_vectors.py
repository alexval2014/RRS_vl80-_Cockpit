import csv,io,struct,math
from pathlib import Path
data=Path(__file__).with_name('RRS110_WIRE_VECTORS.tsv').read_text(encoding='utf-8')
def f(x): return struct.unpack('>f',struct.pack('>f',x))[0]
def make(t,p): return struct.pack('>IBBI',len(p)+10,t,0,len(p))+p
def cmd(cab,id,val,params,priority): return make(30,struct.pack('>iiHdI',7,cab,id,f(val),len(params))+b''.join(struct.pack('>d',f(p)) for p in params)+struct.pack('>b',priority))
expected={
'control_n0':cmd(0,129,3,[],1),
'control_n1':cmd(1,149,0.1,[-2.5],1),
'control_negative_zero':cmd(0,131,-0.0,[],2),
'init':make(39,struct.pack('>iiid',7,1,141,1)),
'get_no_compression':make(40,struct.pack('>ib',7,1)),
'get_allow_compression':make(40,struct.pack('>ib',7,0)),
'feedback_three':make(41,struct.pack('>iI3d',7,3,1,2,3.5)),
'priority_full':make(42,struct.pack('>ib',7,2))}
def validate(b):
    if len(b)<10: return False
    total,t,comp,plen=struct.unpack_from('>IBBI',b)
    if total!=len(b) or comp!=0 or plen!=len(b)-10: return False
    p=b[10:]
    if t==30:
        if len(p)<23: return False
        _,_,_,value,n=struct.unpack_from('>iiHdI',p)
        if len(p)!=23+8*n or not math.isfinite(value): return False
        return all(math.isfinite(x[0]) for x in struct.iter_unpack('>d',p[22:-1])) and 0<=p[-1]<=4
    if t==39: return len(p)==20 and math.isfinite(struct.unpack_from('>d',p,12)[0])
    if t in (40,42): return len(p)==5 and p[-1]<=(1 if t==40 else 4)
    if t==41:
        if len(p)<8: return False
        return len(p)==8+8*struct.unpack_from('>I',p,4)[0] and all(math.isfinite(x[0]) for x in struct.iter_unpack('>d',p[8:]))
    return False
pos=neg=0
for row in csv.DictReader(io.StringIO(data),delimiter='\t'):
    b=bytes.fromhex(row['hex'])
    assert len(b)==int(row['bytes'])
    if row['expected_codec']=='ACCEPT':
        assert b==expected.pop(row['name']),row['name']
        assert validate(b),row['name']
        pos+=1
    else:
        assert not validate(b),row['name']
        neg+=1
assert not expected
print(f'Independent Python struct: {pos} positive byte comparisons, {neg} negative rejection checks PASS; no Qt or live server run')
