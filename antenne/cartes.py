import pcbnew,os
mm=pcbnew.FromMM;L,C,F0,G,S=20.5,3.4,4.8,27.,23.5
def new(s,name,thick):
    b=pcbnew.BOARD();b.GetDesignSettings().SetBoardThickness(mm(thick));b.GetDesignSettings().m_CopperEdgeClearance=mm(.2)
    r=pcbnew.PCB_SHAPE(b);r.SetShape(pcbnew.SHAPE_T_RECT);r.SetStart(P(-s/2,-s/2));r.SetEnd(P(s/2,s/2));r.SetLayer(pcbnew.Edge_Cuts);r.SetWidth(mm(.1));b.Add(r);return b
O=50.
P=lambda x,y:pcbnew.VECTOR2I(mm(O+x),mm(O-y))       # vue de face (+z), y vers le haut
def net(b,n):
    k=pcbnew.NETINFO_ITEM(b,n);b.Add(k);return k
def poly(b,pts,layer,n=None):
    z=pcbnew.ZONE(b);z.SetLayer(layer);o=z.Outline();o.NewOutline()
    for p in pts:o.Append(P(*p))
    z.SetMinThickness(mm(.2));z.SetLocalClearance(mm(.5));z.SetPadConnection(pcbnew.ZONE_CONNECTION_FULL);z.SetIslandRemovalMode(pcbnew.ISLAND_REMOVAL_MODE_NEVER)
    if n:z.SetNet(n)
    b.Add(z)
def pad(f,num,x,y,w,h,layers,n,drill=None):
    p=pcbnew.PAD(f);p.SetNumber(num);p.SetPosition(P(x,y));p.SetPos0(P(x,y)-f.GetPosition());p.SetSize(pcbnew.VECTOR2I(mm(w),mm(h)));p.SetShape(pcbnew.PAD_SHAPE_OVAL if drill else pcbnew.PAD_SHAPE_RECT)
    if drill:p.SetAttribute(pcbnew.PAD_ATTRIB_PTH);p.SetDrillShape(pcbnew.PAD_DRILL_SHAPE_OBLONG);p.SetDrillSize(pcbnew.VECTOR2I(mm(drill[0]),mm(drill[1])));p.SetLayerSet(pcbnew.PAD.PTHMask())
    else:
        p.SetAttribute(pcbnew.PAD_ATTRIB_SMD);s=pcbnew.LSET()
        for l in layers:s.AddLayer(l)
        p.SetLayerSet(s)
    p.SetNet(n);f.Add(p)
def text(b,t,x,y,layer,sz=1.):
    k=pcbnew.PCB_TEXT(b);k.SetText(t);k.SetPosition(P(x,y));k.SetLayer(layer);k.SetTextSize(pcbnew.VECTOR2I(mm(sz),mm(sz)));k.SetTextThickness(mm(.15));k.SetMirrored(layer==pcbnew.B_SilkS);b.Add(k)
def fp(b):
    f=pcbnew.FOOTPRINT(b);f.SetPosition(P(0,0));f.Reference().SetVisible(False);f.Value().SetVisible(False);b.Add(f);return f
def save(b,n):
    pcbnew.SaveBoard(n,b);b=pcbnew.LoadBoard(n);pcbnew.ZONE_FILLER(b).Fill(b.Zones());pcbnew.SaveBoard(n,b);pcbnew.WriteDRCReport(b,n+'.drc',pcbnew.EDA_UNITS_MILLIMETRES,False)
a=L/2
b=new(S,'patch',.8);n=net(b,'PATCH');poly(b,[(-a+C,-a),(a,-a),(a,a-C),(a-C,a),(-a,a),(-a,-a+C)],pcbnew.B_Cu,n)
pad(fp(b),'1',-F0,0,1.4,2.4,[pcbnew.B_Cu,pcbnew.B_Mask],n)
text(b,'PULPY 5G8 LHCP',0,4,pcbnew.F_SilkS,1.3);text(b,'FACE AVANT',0,1,pcbnew.F_SilkS,1.3);text(b,'< ALIM',-4.5,-2,pcbnew.F_SilkS,1.2);save(b,'patch.kicad_pcb')
b=new(G,'masse',.8);g=net(b,'GND');n=net(b,'FEED');q=G/2-.25
for l in(pcbnew.F_Cu,pcbnew.B_Cu):poly(b,[(-q,-q),(q,-q),(q,q),(-q,q)],l,g)
f=fp(b);pad(f,'1',-F0,0,1.5,2.9,[],n,(.8,2.3));pad(f,'2',-1.4,0,3.2,2.6,[pcbnew.B_Cu,pcbnew.B_Mask],g)
for x in range(-12,13,3):
    for y in range(-12,13,3):
        if abs(x+F0)<2.4 and abs(y)<2.9 or (-3.4<x<.8 and abs(y)<1.9):continue
        k=pcbnew.PCB_VIA(b);k.SetPosition(P(x,y));k.SetWidth(mm(.6));k.SetDrill(mm(.3));k.SetNet(g);b.Add(k)
text(b,'PULPY MASSE',0,8,pcbnew.B_SilkS,1.3);text(b,'TRESSE',2.5,3,pcbnew.B_SilkS);text(b,'AME',-6,3,pcbnew.B_SilkS);text(b,'FACE PATCH  < ALIM',0,-8,pcbnew.F_SilkS,1.1);save(b,'masse.kicad_pcb')
