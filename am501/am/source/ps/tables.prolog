%!
/TableDict 400 dict def TableDict begin

/Txo 0 def
/Tyo 0 def
/Txm 0 def
/Tym 0 def

/Store { exch store } def

/setTframe? { 
 TableDict begin
    /Tframe?    Store 
 end 
} def

/setTdefaults? { 
 TableDict begin
    /Tdefaults? Store 
 end 
} def

/setTdefaults { 
 TableDict begin
    /Tdefaults  Store true setTdefaults? 
 end 
} def

/setTfthick { 
 TableDict begin
    /Tfthick    Store Tfthick       /boxthick Store 
 end 
} def

/setTborder { 
 TableDict begin
    /Tborder    Store Tborder 2 mul /bmargin  Store 
 end 
} def

/setTmargin { 
 TableDict begin
    /Tmargin    Store 
 end 
} def


/setTable { 
 TableDict begin
    setTframe? setTfthick setTborder setTmargin 
 end
} def

.25 .1 .02 true setTable

false setTframe?
false setTdefaults?

/Margin2  { Tmargin 2 div } def

/PM { currentpoint
      transform round exch round exch itransform moveto  } bind def
/RM { rmoveto PM } bind def
/RL { rlineto PM } bind def

/LeadingFactor .25 def
/Leading 0 def
/setLeading       { TableDict begin 72 div /Leading       Store end } def
/setLeadingFactor { TableDict begin        /LeadingFactor Store end } def

/name?    { dup type (nametype)    eq     } def
/array?   { dup type (arraytype)   eq     } def
/string?  { dup type (stringtype)  eq     } def
/integer? { dup type (integertype) eq     } def
/real?    { dup type (realtype)    eq     } def
/number?  { integer? 1 index real? exch pop or } def

/Tfthick  .05 def

/Ul { TableDict begin Txo               Tym                end } def
/Uc { TableDict begin Txo Txm add 2 div Tym                end } def
/Ur { TableDict begin Txm               Tym                end } def
/Cl { TableDict begin Txo               Tyo Tym add 2 div  end } def
/Cc { TableDict begin Txo Txm add 2 div Tyo Tym add 2 div  end } def
/Cr { TableDict begin Txm               Tyo Tym add 2 div  end } def
/Ll { TableDict begin Txo               Tyo                end } def
/Lc { TableDict begin Txo Txm add 2 div Tyo                end } def
/Lr { TableDict begin Txm               Tyo                end } def

/Dn { TableDict begin sub end } def
/Up { TableDict begin add end } def
/Lt { TableDict begin 3 -1 roll exch sub exch end } def
/Rt { TableDict begin 3 -1 roll exch add exch end } def

/Tframe { 
 currentpoint /Tym Store /Txo Store
 Txo bxsize add /Txm Store
 Tym bysize sub /Tyo Store

 Tframe? {
    bxsize Tfthick sub /Tfxsize Store
    bysize Tfthick sub /Tfysize Store
    Tfthick setlinewidth

    0 setlinejoin
    currentpoint
    Tfthick 2 div dup neg   rmoveto
    Tfxsize     0           rlineto 
    currentpoint Tfthick 2 div add /Tym Store Tfthick 2 div add /Txm Store

    0           Tfysize neg rlineto
    Tfxsize neg 0           rlineto 
    currentpoint Tfthick 2 div sub /Tyo Store Tfthick 2 div sub /Txo Store

    closepath
%   gsave
%      1 setgray fill
%   grestore
    PlotDict begin gsave marginr marging marginb setrgbcolor fill grestore end
    Tfthick setlinewidth 0 setgray stroke
    2 setlinejoin
    moveto Tfthick Tborder add dup neg rmoveto
 } if 
} def

/TableLeft 2. def
/MaxWidthList [ 0 ]  def
/Offsets [ 1 ] def

/i 0 def

/zeroarray {
 0 1 MaxWidthList length 1 sub { MaxWidthList exch 0 put } for } def

/zeroarray {
 Tdefaults? 
 { Tdefaults length /tdl Store
   0 1 MaxWidthList length 1 sub 
   { MaxWidthList exch 
        dup tdl lt 1 index Tmaxcol lt and
        { dup Tdefaults exch get Tmargin sub 0 max }
        { 0 } ifelse
     put 
   } for 
 }{ 0 1 MaxWidthList length 1 sub 
    { MaxWidthList exch 0 put } for 
 } ifelse
} def

/Down { { neg Leading sub 0 exch rmoveto }
        { neg             0 exch rmoveto } ifelse
      } def

/UpdateMaxWidth {
 stringwidth pop dup MaxWidthList i get gt 
 { MaxWidthList i 3 -1 roll put } 
 { pop                          } ifelse
} def

/Position { currentpoint exch pop
             Offsets i get TableLeft add exch moveto } def

/Position1 { currentpoint exch pop
             Offsets i 1 add get 
             MaxWidthList i get Tmargin add 2 div sub
             TableLeft add exch moveto } def

/PositionN { currentpoint exch pop
             MaxWidthList i get
             i 1 add 1 ncol i add 1 sub {
                MaxWidthList exch get add
                Tmargin add 
             } for 2 div
             Offsets i get add
             MaxWidthList i get 2 div sub
             TableLeft add exch moveto } def

/SetPath  {
   /CC  {             exch point /txthgt Store tfont Cpath  } def
   /LL  {             exch point /txthgt Store tfont Lpath  } def
   /RR  {             exch point /txthgt Store tfont Rpath  } def
   /CCN { /ncol Store exch point /txthgt Store tfont C0path } def
   /CC0 {             exch point /txthgt Store tfont C0path } def
   /LL0 {             exch point /txthgt Store tfont L0path } def
   /RR0 {             exch point /txthgt Store tfont R0path } def
   /HH  {                                Hpath  } def
   /VV  {                                Vpath  } def
} def

/SetWrite  {
   /CC  {             exch point /txthgt Store tfont Cwrite } def
   /LL  {             exch point /txthgt Store tfont Lwrite } def
   /RR  {             exch point /txthgt Store tfont Rwrite } def
   /CCN { /ncol Store exch point /txthgt Store tfont CNwrite } def
   /CC0 {             exch point /txthgt Store tfont Cwrite } def
   /LL0 {             exch point /txthgt Store tfont Lwrite } def
   /RR0 {             exch point /txthgt Store tfont Rwrite } def
   /HH  {                                Hwrite } def
   /VV  {                                Vwrite } def
} def

/UpdateMaxHgt { txthgt maxhgt gt { txthgt /maxhgt Store } if } def

/Cpath  { UpdateMaxHgt
          dup stringwidth pop 2 div neg 0 rmoveto
          UpdateMaxWidth } def
/Lpath  { UpdateMaxHgt
          MaxWidthList i get 2 div neg 0 rmoveto
          UpdateMaxWidth } def
/Rpath  { UpdateMaxHgt
          dup stringwidth pop neg
          MaxWidthList i get  2 div add 0 rmoveto
          UpdateMaxWidth } def
/C0path { UpdateMaxHgt
          dup stringwidth pop 2 div neg 0 rmoveto
          pop } def
/L0path { UpdateMaxHgt
          MaxWidthList i get 2 div neg 0 rmoveto
          pop } def
/R0path { UpdateMaxHgt
          dup stringwidth pop neg
          MaxWidthList i get  2 div add 0 rmoveto
          pop } def
/Hpath  { true /hlines? Store
          pop j 0 gt 
          { maxhgts j 1 sub get LeadingFactor mul /maxhgt Store } if
        } def
/Vpath  { pop } def

/CNwrite { PositionN
          dup stringwidth pop 2 div neg 0 rmoveto
          show } def
/C1write { Position1
          dup stringwidth pop 2 div neg 0 rmoveto
          show } def
/Cwrite { Position
          dup stringwidth pop 2 div neg 0 rmoveto
          show } def
/Lwrite { Position
          MaxWidthList i get 2 div neg 0 rmoveto
          show } def
/Rwrite { Position
          dup stringwidth pop neg
          MaxWidthList i get  2 div add 0 rmoveto
          show } def
/Hwrite { dup 0 ge {
             0 setlinecap
             setlinewidth Position 
             MaxWidthList i get dup 2 div neg
             Margin2 sub 0 RM
             Tmargin  add 0 RL
             currentpoint stroke moveto
          }
          { pop } ifelse
        } def
/Vwrite { setlinewidth 
          0 setlinecap
          Position currentpoint
          MaxWidthList i get 2 div neg Margin2 sub     0 RM
          0 maxhgts      j get j 0 gt { Leading add } if RL stroke 
          moveto 
        } def

/C  { /CC  } def
/L  { /LL  } def
/R  { /RR  } def
/H  { /HH  } def

/CN { /CCN } def
/C0 { /CC0 } def
/L0 { /LL0 } def
/R0 { /RR0 } def

/V1 { .00  VV  } def
/V2 { .01  VV  } def
/V3 { .02  VV  } def

/H1 .00 def
/H2 .01 def
/H3 .02 def

/|   { /V1  } def
/||  { /V2  } def
/||| { /V3  } def
/-   { TableDict begin H1 end} def  
/--  { TableDict begin H2 end} def
/--- { TableDict begin H3 end} def

% ---------------------------------------------------------------------

 /Aload { aload pop } def

 /tableleft .0 def

/starti { 0 /i Store       } def
/startj { 0 /j Store       } def
/inci   { i 1 add /i Store } def
/incj   { j 1 add /j Store } def

/sety  { currentpoint /y Store pop } def

/Exec {
 {   name?   { cvx exec }
   { number? { HH       }
   { string? { Just     } 
             { exit     } ifelse } ifelse } ifelse
 } loop 
} def

/Line
{ dup 0 get array? 1 index name? exch pop or
  { starti sety pop 
    { array? 
      { dup length 0 gt { Aload } { pop 0 () L } ifelse Exec inci } 
      { Exec                                                  } ifelse
    }forall
  }
  { starti pop Aload Exec } ifelse
} def

% -------------------------------------------------------


/setadjust1 {
 currentpoint
 gsave
   newpath 0 0 moveto
   maxhgts 0 get /txthgt Store 
   txthgt 0 gt {
      tfont (X) false charpath pathbbox 
      txthgt exch sub /adjust1 Store
      pop pop pop
   }
   { 0 /adjust1 Store } ifelse
 grestore
 moveto 
} def

%/sizetable  ( [[...][...]] --- xsize ysize )
 /sizetable {
    false /hlines? Store
    SetPath
    dup length array /maxhgts Store
    gsave 
%      pagecoord 
       t1font
       startj 0 /maxhgt Store
       { 0 /maxhgt Store Line maxhgts j maxhgt put incj } forall
    grestore
    SetWrite
    setadjust1
    0 MaxWidthList { dup 0 gt 
                     { add Tmargin add } { pop } ifelse 
                   } forall
%   Tframe? { true /hlines? Store } if
    hlines? not { Tmargin sub } if
    0 maxhgts   { add Leading add } forall Leading sub
    hlines? not { adjust1 sub } if
    Tframe? {
       exch Tfthick Tborder add dup add add 
       exch Tfthick Tborder add dup add add
    } if
  } def

/MaxColumns?
 { dup 0 /Tmaxcol Store
   { length dup Tmaxcol gt { /Tmaxcol Store } { pop } ifelse } forall
   Tmaxcol
 } def 

/SetOffsets {
 starti
 hlines? { Margin2 } { 0 } ifelse /accum Store
 MaxWidthList length array /Offsets Store
 MaxWidthList {
    dup 0 gt {
       dup 2 div accum add Offsets i 3 -1 roll put
       accum add Tmargin add /accum Store inci
    }
    {  dup 2 div accum add Offsets i 3 -1 roll put
       accum add /accum Store inci
    } ifelse
 } forall
} def

%%/tableblock  ( [[...][...]] x y --- ) write text block at current point
 /tableblock {
  TableDict begin
  gsave
    pagecoord 
    moveto
    Angle rotate
    t1font
    dup MaxColumns? array /MaxWidthList Store zeroarray
    sizetable /bysize Store /bxsize Store
    SetOffsets
    jx 2 div .5 add neg bxsize mul
    jy 2 div neg .5 add bysize mul 
    rmoveto startj
    Tframe
    currentpoint pop /TableLeft Store
    hlines? not { 0 adjust1 rmoveto } if
    { maxhgts j get 
      j 0 gt Down
      Line incj
    } forall
    0 setAngle
    false setTdefaults?
  grestore
  end
} def

/textblock { false setTframe? tableblock } def
/textbox   { true  setTframe? tableblock } def

end 


% ---------------- Global Definitions --------------------

/setTframe?       TableDict begin /setTframe?       load end def
/setTdefaults?    TableDict begin /setTdefaults?    load end def
/setTdefaults     TableDict begin /setTdefaults     load end def
/setTfthick       TableDict begin /setTfthick       load end def
/setTborder       TableDict begin /setTborder       load end def
/setTmargin       TableDict begin /setTmargin       load end def
/setTable         TableDict begin /setTable         load end def
/setLeading       TableDict begin /setLeading       load end def
/setLeadingFactor TableDict begin /setLeadingFactor load end def
/Ul               TableDict begin /Ul               load end def
/Uc               TableDict begin /Uc               load end def
/Ur               TableDict begin /Ur               load end def
/Cl               TableDict begin /Cl               load end def
/Cc               TableDict begin /Cc               load end def
/Cr               TableDict begin /Cr               load end def
/Ll               TableDict begin /Ll               load end def
/Lc               TableDict begin /Lc               load end def
/Lr               TableDict begin /Lr               load end def
/Dn               TableDict begin /Dn               load end def
/Up               TableDict begin /Up               load end def
/Lt               TableDict begin /Lt               load end def
/Rt               TableDict begin /Rt               load end def
/C                TableDict begin /C                load end def
/L                TableDict begin /L                load end def
/R                TableDict begin /R                load end def
/CN               TableDict begin /CN               load end def
/C0               TableDict begin /C0               load end def
/L0               TableDict begin /L0               load end def
/R0               TableDict begin /R0               load end def
/|                TableDict begin /|                load end def
/||               TableDict begin /||               load end def
/|||              TableDict begin /|||              load end def
/-                TableDict begin /-                load end def
/--               TableDict begin /--               load end def
/---              TableDict begin /---              load end def
/tableblock       TableDict begin /tableblock       load end def
/textblock        TableDict begin /textblock        load end def
/textbox          TableDict begin /textbox          load end def


