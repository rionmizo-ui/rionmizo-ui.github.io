// なめらか版：ドットの画面（160×240）を、表示するときに輪郭なめらかに描き直す。
// ゲームの中身はドット版と同じ。#screen の上に WebGL の絵を重ね、元の画面はタッチ用に残す。
(function () {
  var src = document.getElementById('screen');
  if (!src) return;
  var out = document.createElement('canvas');
  var gl = out.getContext('webgl', { premultipliedAlpha: false, antialias: false });
  if (!gl || !gl.getExtension('OES_standard_derivatives')) return;   // 使えない端末はドット版のまま
  var wrap = src.parentNode;
  wrap.style.position = 'relative';
  out.style.cssText = 'position:absolute;pointer-events:none;border-radius:4px;image-rendering:auto;';
  wrap.appendChild(out);

  var VS = 'attribute vec2 a;uniform float F;varying vec2 uv;void main(){uv=a*0.5+0.5;if(F>0.5)uv.y=1.0-uv.y;gl_Position=vec4(a,0.0,1.0);}';
  var FS = [
    '#extension GL_OES_standard_derivatives : enable',
    'precision highp float;',
    'uniform sampler2D T;uniform vec2 S;uniform float AA;varying vec2 uv;',
    // Catmull-Rom：元のドットの中心では必ずそのドットの色になる（目や1ドットの線が消えない）
    'float cr(float x){x=abs(x);return x<1.0?(1.5*x-2.5)*x*x+1.0:(x<2.0?((-0.5*x+2.5)*x-4.0)*x+2.0:0.0);}',
    'vec3 px(vec2 p){return texture2D(T,(p+0.5)/S).rgb;}',
    'float same(vec3 a,vec3 b){vec3 d=abs(a-b);return max(max(d.r,d.g),d.b)<0.03?1.0:0.0;}',
    'void main(){',
    '  vec2 p=uv*S-0.5;vec2 b=floor(p);vec2 f=p-b;',
    '  vec3 c[16];float w[16];',
    '  for(int j=0;j<4;j++)for(int i=0;i<4;i++){',
    '    c[j*4+i]=px(b+vec2(float(i-1),float(j-1)));',
    '    w[j*4+i]=cr(float(i-1)-f.x)*cr(float(j-1)-f.y);}',
    // 近い4つのドットの色を候補にして、まわり16ドットでの「その色らしさ」をくらべる
    '  vec3 c1=c[5],c2=c[5];float s1=-9.0,s2=-9.0;',
    '  for(int k=0;k<4;k++){',
    '    int id=k==0?5:(k==1?6:(k==2?9:10));',
    '    vec3 cc=c[5];if(id==6)cc=c[6];if(id==9)cc=c[9];if(id==10)cc=c[10];',
    '    float s=0.0;for(int m=0;m<16;m++)s+=w[m]*same(cc,c[m]);',
    '    if(s>s1){if(same(cc,c1)<0.5){s2=s1;c2=c1;}c1=cc;s1=s;}',
    '    else if(s>s2&&same(cc,c1)<0.5){s2=s;c2=cc;}}',
    '  if(s2<-8.0||AA<0.5){gl_FragColor=vec4(c1,1.0);return;}',
    '  float d=s1-s2;float fw=max(fwidth(d),1e-4);',
    '  gl_FragColor=vec4(mix(c2,c1,clamp(0.5+0.5*d/fw,0.5,1.0)),1.0);',
    '}'
  ].join('\n');
  function sh(t, s) { var o = gl.createShader(t); gl.shaderSource(o, s); gl.compileShader(o); return o; }
  var pr = gl.createProgram();
  gl.attachShader(pr, sh(gl.VERTEX_SHADER, VS)); gl.attachShader(pr, sh(gl.FRAGMENT_SHADER, FS)); gl.linkProgram(pr);
  if (!gl.getProgramParameter(pr, gl.LINK_STATUS)) { out.remove(); return; }
  gl.useProgram(pr);
  var buf = gl.createBuffer(); gl.bindBuffer(gl.ARRAY_BUFFER, buf);
  gl.bufferData(gl.ARRAY_BUFFER, new Float32Array([-1, -1, 1, -1, -1, 1, 1, 1]), gl.STATIC_DRAW);
  var loc = gl.getAttribLocation(pr, 'a'); gl.enableVertexAttribArray(loc); gl.vertexAttribPointer(loc, 2, gl.FLOAT, false, 0, 0);
  function mkTex() {
    var t = gl.createTexture(); gl.bindTexture(gl.TEXTURE_2D, t);
    [gl.TEXTURE_MIN_FILTER, gl.TEXTURE_MAG_FILTER].forEach(function (k) { gl.texParameteri(gl.TEXTURE_2D, k, gl.NEAREST); });
    [gl.TEXTURE_WRAP_S, gl.TEXTURE_WRAP_T].forEach(function (k) { gl.texParameteri(gl.TEXTURE_2D, k, gl.CLAMP_TO_EDGE); });
    return t;
  }
  var uS = gl.getUniformLocation(pr, 'S'), uAA = gl.getUniformLocation(pr, 'AA'), uF = gl.getUniformLocation(pr, 'F');
  gl.uniform1i(gl.getUniformLocation(pr, 'T'), 0);
  var tex = mkTex();
  function place() {
    var r = src.getBoundingClientRect(), wr = wrap.getBoundingClientRect();
    out.style.left = (r.left - wr.left) + 'px'; out.style.top = (r.top - wr.top) + 'px';
    out.style.width = r.width + 'px'; out.style.height = r.height + 'px';
    // 描く細かさは表示サイズに合わせる（重くなりすぎないよう元の6倍まで。1回で描き直す）
    var k = Math.min((window.devicePixelRatio || 1) * r.width / src.width, 6);
    var w = Math.max(1, Math.round(src.width * k)), h = Math.max(1, Math.round(src.height * k));
    if (out.width !== w || out.height !== h) { out.width = w; out.height = h; }
  }
  function frame() {
    place();
    gl.viewport(0, 0, out.width, out.height);
    gl.bindTexture(gl.TEXTURE_2D, tex);
    gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, gl.RGBA, gl.UNSIGNED_BYTE, src);
    gl.uniform2f(uS, src.width, src.height); gl.uniform1f(uAA, 1); gl.uniform1f(uF, 1);
    gl.drawArrays(gl.TRIANGLE_STRIP, 0, 4);
    requestAnimationFrame(frame);
  }
  src.style.opacity = '0';
  requestAnimationFrame(frame);
})();
