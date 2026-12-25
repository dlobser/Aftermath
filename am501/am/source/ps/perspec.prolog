/PerspecDict 20 dict def PerspecDict begin

/Tilt 45 def
/Z     8 def

/Y { % of Xt
  Tilt cos Yt mul Z mul
  Tilt sin Yt mul Z add div
} def

/X { % of Xt,Yt
  Z Tilt sin Yt mul Z add div Xt mul
} def

/First? true def

/Lineto {
  /Yt Store /Xt Store
  X Y lineto
} def

/Moveto {
  First? { newpath false /First? Store } if
  /Yt Store /Xt Store
  X Y moveto
} def 

/Curveto {
  /Yt3 Store /Xt3 Store
  /Yt2 Store /Xt2 Store
  /Yt1 Store /Xt1 Store
  Xt1 Yt1 SetXY X Y
  Xt2 Yt2 SetXY X Y
  Xt3 Yt3 SetXY X Y
  curveto
} def

/ClosePath { closepath } def

/PerspecPath {
  PerspecDict begin
     true /First? Store
     /Moveto    load
     /Lineto    load
     /Curveto   load
     /ClosePath load pathforall 
  end 
} def

end

% ----------------------------------------------------

/CircDict 20 dict def CircDict begin

/Yc 1 def

/alpha { Ym Yc sub atan } def

/XC { Xt alpha sin Yt Yc sub mul        } def
/YC { Xt alpha cos Yt Yc sub mul Yc add } def 

/Lineto {
  SetXY
  Xlast Ylast /Yt0 Store /Xt0 Store

  Xt Xt0 sub .375 mul Xt0 add /Xt1 Store
  Yt Yt0 sub .375 mul Yt0 add /Yt1 Store

  Xt Xt0 sub .625 mul Xt0 add /Xt2 Store
  Yt Yt0 sub .625 mul Yt0 add /Yt2 Store

  Xt1 Yt1 Xt2 Yt2 Xt Yt CurvetoC
} def

/Moveto {
  First? { newpath false /First? Store } if
  /Ylast Store /Xlast Store
   Xlast Ylast SetXY
   XC YC moveto
} def 

/Curveto { 
  /Ylast Store /Xlast Store
   Xlast Ylast
  /Yt3 Store /Xt3 Store
  /Yt2 Store /Xt2 Store
  /Yt1 Store /Xt1 Store
   Xt1 Yt1 SetXY XC YC
   Xt2 Yt2 SetXY XC YC
   Xt3 Yt3 SetXY XC YC
  curveto
} def

/ClosePath { closepath } def

/CircPath {
  CircDict begin
     /Moveto     load
     /Lineto     load
     /Curveto    load
     /ClosePath  load pathforall
  end
} def

end

% ----------------------------------------------------

/CircPath    CircDict    begin /CircPath    load end def
/PerspecPath PerspecDict begin /PerspecPath load end def

/setTilt    { PerspecDict begin /Tilt Store end } def
/setZ       { PerspecDict begin /Z    Store end } def
/setCradius {    CircDict begin /Yc   Store end } def

/SetXY {
  userdict begin /Yt Store /Xt Store end
} def

