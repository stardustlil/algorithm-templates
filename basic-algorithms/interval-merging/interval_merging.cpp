/*
    区间合并：
    
        把各个区间的并集合并为一个区间
        
        例如：
            输入n个区间，把所有有交集的区间合并，输出合并后的区间个数

    (端点问题：端点相交也算有交集)

    步骤:
        1.按照所有区间的左端点排序
        2.扫描整个区间，扫描过程合并所有可能有交集的区间
*/

// 将所有存在交集的区间合并
void merge(vector<PII> &segs)
{
    vector<PII> res;

    sort(segs.begin(), segs.end());

    int st = -2e9, ed = -2e9;
    for (auto seg : segs)
        if (ed < seg.first)
        {
            if (st != -2e9) res.push_back({st, ed});
            st = seg.first, ed = seg.second;
        }
        else ed = max(ed, seg.second);
    
    //最后区间放入答案中。
    if (st != -2e9) res.push_back({st, ed});

    segs = res;
}

作者：yxc
链接：https://www.acwing.com/blog/content/277/
来源：AcWing
著作权归作者所有。商业转载请联系作者获得授权，非商业转载请注明出处。
