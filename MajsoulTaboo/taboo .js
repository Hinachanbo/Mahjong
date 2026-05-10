app.Taboo = {
  _find_near_char: function(P){return this[$j[6514]][P]&&this[$H[6514]][P]!=P?(this[$j[6514]][P]=this[$5[6534]](this[$c[6514]][P]),this[$j[6514]][P]):P;},
  _build_near_char: function(P){this[$H[6514]]={};for(var F=0;F<P[$r[4]];F++)for(var g=P[F],z=0;z<g[$O[4]];z++){var p=g[z],J=this[$S[6534]](p);z>0&&(this[$c[6514]][J]=this[$5[6534]](g[0]));}},
  _remove_biaodian: function(P){if($c[768]!=GameMgr[$O[3748]])return P;var F='0'[$S[80]](0),g='a'[$5[80]](0);P=P[$K[571]]();for(var z='',p=0;p<P[$U[4]];p++){var J=P[$5[80]](p);(J>256||J>=g&&g+26>J||J>=F&&F+10>J)&&(z+=P[$5[55]](p));}return z;},
  _normalize_str: function(P){var F='0'[$S[80]](0),g='a'[$K[80]](0);P=P[$5[571]]();for(var z='',p=0;p<P[$U[4]];p++){var J=P[$5[80]](p);(J>256||J>=g&&g+26>J||J>=F&&F+10>J)&&(z+=this[$K[6534]](P[$5[55]](p)));}return z;},
  init: function(P,g){this[$K[6535]](g);for(var z=[],p=[],J=0;J<P[$U[4]];J++)P[J].s=P[J].near?this[$U[6396]](P[J].s):this[$K[6536]](P[J].s),P[J].type?z.push({s:P[J].s,id:J+3}):p.push({s:P[J].s,id:J+3});this[$H[6515]]=new F(z),this[$H[6516]]=new F(p);},
  add_extra_word: function(P,F){return P=this[$5[6536]](P),this.test(P)?!0:1==F?this[$H[6515]][$r[6395]](P):this[$j[6516]][$O[6395]](P);},
  remove_extra_word: function(P,F){P=this[$K[6536]](P),1==F?this[$H[6515]][$S[6531]](P):this[$c[6516]][$S[6531]](P);},
  test: function(P){P=this[$5[6536]](P);var F=null;if(this[$H[6516]]&&(F=this[$c[6516]][$5[6533]](P)),F)return F;if(this[$j[6515]]&&(F=this[$c[6515]][$S[6532]](P)),F)return F;var g=this[$r[6396]](P);if(g!=P){if(this[$H[6516]]&&(F=this[$c[6516]][$S[6533]](g)),F)return F;if(this[$c[6515]]&&(F=this[$c[6515]][$K[6532]](g)),F)return F;}return null;},
}
