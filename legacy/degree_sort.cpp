struct point{
    ll x,y;
};
ld degree(point p, point q, ll x, ll y){
    p.x -= x, q.x -= x, p.y -= y, q.y -= y;
    ld res = (atan2((ld)(q.y), (ld)(q.x)) - atan2((ld)(p.y), (ld)(p.x))) * 180 / PI;
    if(res<0) res += 360;
    return res;
}
