%!
/ArtDict 1000 dict def ArtDict begin

/artcontext 10 array def

/Art {
  ArtDict begin
     iart 0 eq { ArtDict begin } if
      pushart
     /ym Store /xm Store
     /yo Store /xo Store
     moveto
     /hw Store /ar Store /hw? Store

     currentpoint translate Angle rotate 0 setAngle

     hw? {
        hw ym yo sub div dup scale
        ar 1 scale
     }{ hw xm xo sub div dup scale
        1 ar scale
     } ifelse

     xo neg yo neg translate

     jx 2 div .5 add neg xm xo sub mul
     jy 2 div .5 add neg ym yo sub mul translate
  end
} def

/cmeasure {
    /ch Store
    gsave
       pushart
          0 0 moveto
          matrix currentmatrix dup 1 get exch 0 get atan rotate
          currentfont /FontName get /Courier eq
          ch exch charpath
          /next_ch currentpoint pop     def % x to start of next letter
                   flattenpath pathbbox
          /ury     exch def /urx exch   def % Upper right y
          /lly     exch def /llx exch   def % Lower left y
          /ht_ch   ury lly sub          def % Overall Height
          /wd_ch   urx llx sub          def % Overall Width
          /ltrspc  next_ch urx sub      def % Space from bbox to next char
          /xch     wd_ch -2 div llx sub def % 
          /ych     ht_ch -2 div lly sub def
       popart
    grestore
} def

/decart { iart 1 sub /iart Store } def

/EndArt { 
 ArtDict begin
    popart iart 0 eq { end } if 
 end
} def

/iart 0 def

/incart { iart 1 add /iart Store } def

/pushart { 
 ArtDict begin
    artcontext iart matrix currentmatrix put
    incart
 end
} def

/popart {
 ArtDict begin
    decart
    artcontext iart get setmatrix
 end
} def

end

% ------------------- Circular Text -----------------------

/circtextdict 50 dict def circtextdict begin

/count 0 def

/Square { dup mul } def

/insidecircletext {
  circtextdict begin
    /radius      exch def
    /Arc         exch def
    /Start       exch def
    /ptsize      exch def
    /Str         exch def
    /xradius radius ptsize point add def
    (X) cmeasure ht_ch /Ptsize Store
    Arc 2 div /HA2 Store
    Start HA2 sub /HA1 Store
    gsave
      translate
      Str findhalfangle /HA3 Store
      HA1 rotate
      Str { ( ) dup 0 4 -1 roll put insideplacechar } forall 
    grestore
  end
} def

/outsidecircletext {
  circtextdict begin
    /radius      exch def
    /Arc         exch def
    /Start       exch def
    /ptsize      exch def
    /Str         exch def
    /xradius radius def
    (X) cmeasure ht_ch /Ptsize Store
    Arc 2 div /HA2 Store
    Start HA2 add /HA1 Store
    gsave
      translate
      Str findhalfangle /HA3 Store
      HA1 rotate
      Str { ( ) dup 0 4 -1 roll put outsideplacechar } forall
    grestore
  end
} def

/CharWidth {cmeasure ch ( ) eq {next_ch}{wd_ch}ifelse} def

/Mkern {
 16 sub dup 0 gt 
 {      16 div Ptsize mul xradius atan     }
 {  abs 16 div Ptsize mul xradius atan neg } ifelse
} def

/CharAngles { 
 gsave 
    0 exch {
        dup 32 ge
        { ( ) dup 0 4 -1 roll put CharWidth 2 div 
          xradius atan 2 mul add
        }
        { Mkern add } ifelse
    } forall
 grestore
} def

/findhalfangle { 
 CharAngles 2 div
} def

/insideplacechar { 
 /char Store
 char 0 get 32 ge {
    /halfangle char findhalfangle def 
     halfangle HA3 div HA2 HA3 sub mul /AA Store
     gsave
       halfangle AA add rotate
       radius Ptsize add 0 translate
       90 rotate
       char CharWidth
       2 div neg 0 moveto
       char show
     grestore
     halfangle AA add 2 mul rotate
  }
  { char 0 get Mkern rotate } ifelse
} def

/outsideplacechar { 
 /char Store
 char 0 get 32 ge {
    /halfangle char findhalfangle def 
     halfangle HA3 div HA2 HA3 sub mul /AA Store
     gsave
       halfangle AA add neg rotate
       radius 0 translate
       270 rotate
       char CharWidth
       2 div neg 0 moveto
       char show
     grestore
     halfangle AA add 2 mul neg rotate
  }
  { char 0 get Mkern neg rotate } ifelse
} def

/pi 3.1415923 def

end 

/PerspecDict 100 dict def PerspecDict begin

/Xt1 0 def /Yt1 0 def /Zt1 0 def
/Xt2 0 def /Yt2 0 def /Zt2 0 def
/Xt3 0 def /Yt3 0 def /Zt3 0 def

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

/CircDict 100 dict def CircDict begin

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

  Xt1 Yt1 Xt2 Yt2 Xt Yt Curveto 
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

% -------------------------------------------------------

/PerDrawDict 100 dict def PerDrawDict begin

/Xt1 0 def /Yt1 0 def /Zt1 0 def
/Xt2 0 def /Yt2 0 def /Zt2 0 def
/Xt3 0 def /Yt3 0 def /Zt3 0 def

/Z3 1 def
/Tilt3 0 def
/Ang3  0 def
/cs    1 def
/ss    0 def 

/Yadj { Zt Tilt3 sin mul sub } def
/Zadj { Zt Tilt3 cos mul add } def

/Y3 { 
  Tilt3 cos Yt mul Yadj Z3 mul
  Tilt3 sin Yt mul Zadj Z3 add div
} def

/X3 { 
  Z3 Zadj Tilt3 sin Yt mul Z3 Zadj add div Xt mul
} def


/L3 { PerDrawDict begin setXYZ X3 Y3 lineto end } def
/M3 { PerDrawDict begin setXYZ X3 Y3 moveto end } def
/C3 { 
  PerDrawDict begin 
     /Zt3 Store /Yt3 Store /Xt3 Store
     /Zt2 Store /Yt2 Store /Xt2 Store
     /Zt1 Store /Yt1 Store /Xt1 Store
     Xt1 Yt1 Zt1 setXYZ X3 Y3
     Xt2 Yt2 Zt2 setXYZ X3 Y3
     Xt3 Yt3 Zt3 setXYZ X3 Y3
     curveto
  end
} def
  
end

% ---------------- Global Definitions -------------------

/Art               ArtDict      begin /Art               load end def
/cmeasure          ArtDict      begin /cmeasure          load end def
/EndArt            ArtDict      begin /EndArt            load end def
/pushart           ArtDict      begin /pushart           load end def
/popart            ArtDict      begin /popart            load end def
/insidecircletext  circtextdict begin /insidecircletext  load end def
/outsidecircletext circtextdict begin /outsidecircletext load end def
/M3                PerDrawDict  begin /M3                load end def
/L3                PerDrawDict  begin /L3                load end def
/C3                PerDrawDict  begin /C3                load end def

/CircPath    CircDict    begin /CircPath    load end def
/PerspecPath PerspecDict begin /PerspecPath load end def

/setTilt    { PerspecDict begin /Tilt Store end } def
/setZ       { PerspecDict begin /Z    Store end } def
/setCradius {    CircDict begin /Yc   Store end } def

/SetXY {
  systemdict begin /Yt Store /Xt Store end
} def

/setXYZ {
  PerDrawDict begin
     /Zt Store /Yt Store /Xt Store 
     Xt cs mul     Yt ss mul add
     Xt ss neg mul Yt cs mul add /Yt Store /Xt Store
  end
} def

/setZ3    { PerDrawDict begin /Z3    Store end } bind def
/setTilt3 { PerDrawDict begin /Tilt3 Store end } bind def
/setAng3  {
  PerDrawDict begin
    /Ang3 Store
    Ang3 cos /cs Store
    Ang3 sin /ss Store
  end
} def


