// Created by inigo quilez - iq/2013
// License Creative Commons Attribution-NonCommercial-ShareAlike 3.0 Unported License.

// The source code for these videos from 2009: 
// https://www.youtube.com/watch?v=eKUh4nkmQbc
// https://www.youtube.com/watch?v=erS6SKqtXLY

// More info here: http://iquilezles.org/www/articles/mandelbulb/mandelbulb.htm

// See https://www.shadertoy.com/view/MdfGRr to see the Julia counterpart

#version 450

vec2 isphere( in vec4 sph, in vec3 ro, in vec3 rd )
{
    vec3 oc = ro - sph.xyz;
    
	float b = dot(oc,rd);
	float c = dot(oc,oc) - sph.w*sph.w;
    float h = b*b - c;
    
    if( h<0.0 ) return vec2(-1.0);

    h = sqrt( h );

    return -b + vec2(-h,h);
}

float map( in vec3 p, out vec4 resColor )
{
    vec3 w = p;
    float m = dot(w,w);

    vec4 trap = vec4(abs(w),m);
	float dz = 1.0;
    
    
	for( int i=0; i<4; i++ )
    {
#if 1
        float m2 = m*m;
        float m4 = m2*m2;
		dz = 8.0*sqrt(m4*m2*m)*dz + 1.0;

        float x = w.x; float x2 = x*x; float x4 = x2*x2;
        float y = w.y; float y2 = y*y; float y4 = y2*y2;
        float z = w.z; float z2 = z*z; float z4 = z2*z2;

        float k3 = x2 + z2;
        float k2 = inversesqrt( k3*k3*k3*k3*k3*k3*k3 );
        float k1 = x4 + y4 + z4 - 6.0*y2*z2 - 6.0*x2*y2 + 2.0*z2*x2;
        float k4 = x2 - y2 + z2;

        w.x = p.x +  64.0*x*y*z*(x2-z2)*k4*(x4-6.0*x2*z2+z4)*k1*k2;
        w.y = p.y + -16.0*y2*k3*k4*k4 + k1*k1;
        w.z = p.z +  -8.0*y*k4*(x4*x4 - 28.0*x4*x2*z2 + 70.0*x4*z4 - 28.0*x2*z2*z4 + z4*z4)*k1*k2;
#else
		dz = 8.0*pow(m,3.5)*dz + 1.0;
        
        float r = length(w);
        float b = 8.0*acos( clamp(w.y/r, -1.0, 1.0));
        float a = 8.0*atan( w.x, w.z );
        w = p + pow(r,8.0) * vec3( sin(b)*sin(a), cos(b), sin(b)*cos(a) );
#endif        
        
        trap = min( trap, vec4(abs(w),m) );

        m = dot(w,w);
		if( m > 4.0 )
            break;
    }
    trap.x = m;
    resColor = trap;

    return 0.25*log(m)*sqrt(m)/dz;
}

float intersect( in vec3 ro, in vec3 rd, out vec4 rescol, float fov )
{
    float res = -1.0;

    // bounding volume
    vec2 dis = isphere( vec4( 0.0, 0.0, 0.0, 1.25 ), ro, rd );
    if( dis.y<0.0 )
        return -1.0;

    dis.x = max( dis.x, 0.0 );
    dis.y = min( dis.y, 100.0 );

	vec4 trap;

	float fovfactor = 1.0/sqrt(1.0+fov*fov);

	float t = dis.x;
	for( int i=0; i<128; i++  )
    { 
        vec3 p = ro + rd*t;

        float surface = clamp( 0.002*t*fovfactor, 0.0002, 1.0 );

		float dt = map( p, trap );
		if( t>dis.y || dt<surface ) break;

        t += dt;
    }
    
    
    if( t<dis.y )
    {
        rescol = trap;
        res = t;
    }

    return res;
}

float softshadow( in vec3 ro, in vec3 rd, float mint, float k )
{
    float res = 1.0;
    float t = mint;
    for( int i=0; i<64; i++ )
    {
        vec4 kk;
        float h = map(ro + rd*t, kk);
        res = min( res, k*h/t );
        if( res<0.001 ) break;
        t += clamp( h, 0.01, 0.2 );
    }
    return clamp( res, 0.0, 1.0 );
}

vec3 calcNormal( in vec3 pos, in float t, in float fovfactor )
{
    vec4 tmp;
    float surface = clamp( 0.5 * 0.002*t*fovfactor, 0.0002, 1.0 );
    vec2 eps = vec2( surface, 0.0 );
	return normalize( vec3(
           map(pos+eps.xyy,tmp) - map(pos-eps.xyy,tmp),
           map(pos+eps.yxy,tmp) - map(pos-eps.yxy,tmp),
           map(pos+eps.yyx,tmp) - map(pos-eps.yyx,tmp) ) );

}

layout(location = 0 ) in vec2 fragCoord;
layout(location = 0) out vec4 fragColor;

void main( )
{
    vec2 s = ( -vec2( 512, 512 ) + 2.0*fragCoord) / 512.0f;

    float time = 1.0f *.15;

	vec3 light1 = vec3(  0.577, 0.577, -0.577 );
	vec3 light2 = vec3( -0.707, 0.000,  0.707 );


	float r = 1.4+0.1*cos(.29*time);
	vec3  ro = vec3( r*cos(.33*time), 0.8*r*sin(.37*time), r*sin(.31*time) );
	vec3  ta = vec3(0.0,0.1,0.0);
	float cr = 0.5*cos(0.1*time);

    vec3 cw = normalize(ta-ro);
	vec3 cp = vec3(sin(cr), cos(cr),0.0);
	vec3 cu = normalize(cross(cw,cp));
	vec3 cv = normalize(cross(cu,cw));
	float fov = 1.5;
	vec3 rd = normalize( s.x*cu + s.y*cv + fov*cw );

	vec3 col;
	vec4 tra;
    float t = intersect( ro, rd, tra, fov );
    if( t<0.0 )
    {
     	col = 1.3*vec3(0.8,.95,1.0)*(0.7+0.3*rd.y);
		col += vec3(0.8,0.7,0.5)*pow( clamp(dot(rd,light1),0.0,1.0), 32.0 );
	}
	else
	{
		vec3 pos = ro + t*rd;
        vec3 nor = calcNormal( pos, t, fov );
        vec3 hal = normalize( light1-rd);
        vec3 ref = reflect( rd, nor );
        
        col = vec3(1.0,1.0,1.0)*0.3;
        col = mix( col, vec3(1.0,0.4,0.2), tra.w*tra.w );
		col = mix( col, vec3(1.5,0.5,0.5), (tra.y) );
		col = mix( col, vec3(0.5,0.9,1.0), tra.z*tra.z );
        col *= 0.4;
        
        
		float dif1 = clamp( dot( light1, nor ), 0.0, 1.0 );
		float dif2 = clamp( 0.5 + 0.5*dot( light2, nor ), 0.0, 1.0 );
        float occ = 0.05*log(tra.x);
        float sha = softshadow( pos,light1, 0.0001, 32.0 );
        float fre = 0.02 + 0.98*pow( clamp(1.0-dot(-rd,nor),0.0,1.0), 5.0 );
        float spe = pow( clamp(dot(nor,hal),0.0,1.0), 12.0 )*dif1*fre*sha;
        
		vec3 lin  = 1.5*vec3(0.15,0.20,0.23)*(0.7+0.3*nor.y)*(0.2+0.8*occ);
		     lin += 3.5*vec3(1.00,0.90,0.60)*dif1*sha;
		     lin += 4.0*vec3(0.15,0.15,0.15)*dif2*occ;
             lin += 2.0*vec3(0.30,0.30,0.30)*(0.02+0.98*occ);
		col *= lin;
        col += spe*10.0;
    }

	col = sqrt( col );

	fragColor = vec4( col, 1.0 );
}