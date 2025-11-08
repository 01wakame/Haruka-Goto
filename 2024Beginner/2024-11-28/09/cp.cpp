    //再びラベリング，逆ラスタスキャン
    int dx2[4] = {1, 1, -1, -1}, dy2[4] = {0, 1, 1, 0}; 
    for(int j=h;j>=0;j++){
        for(int i=w;i>=0;i++){
            if(label[j][i]>1){
                bool check=false;
                for(int c=0;c<4;c++){
                    if(j+dy2[c]>=0&&i+dx2[c]>=0&&j+dy2[c]<=h&&i+dx2[c]<=w){
                        if(label[j+dy1[c]][i+dx1[c]]>1&&check==false){
                            label[j][i]=label[j+dy1[c]][i+dx1[c]];
                            point=label[j][i];
                            check=true;
                        }
                        else if(label[j+dy1[c]][i+dx1[c]]>1){
                            if(point>label[j+dy1[c]][i+dx1[c]]){
                                lookup[point]=label[j+dy1[c]][i+dx1[c]];
                                point=label[j+dy1[c]][i+dx1[c]];
                            }
                            if(point<label[j+dy1[c]][i+dx1[c]]){
                                lookup[label[j+dy1[c]][i+dx1[c]]]=point;
                            }
                        }    
                    }
                }
            }   
        }
    }

    int dx2[4] = {1, 0, -1, 1}, dy2[4] = {1, 1, 1, 0};
    for(int j = h; j >= 0; j--){
        for(int i = w; i >= 0; i--){
            if(label[j][i]>1) {
                bool check=false;
                for(int c=0;c<4;c++){
                    if(j+dy2[c]>=0&&i+dx2[c]>=0&&j+dy2[c]<=h&&i+dx2[c]<=w){
                        if(label[j+dy1[c]][i+dx1[c]]>1&&check==false){
                            label[j][i]=label[j+dy1[c]][i+dx1[c]];
                            point=label[j][i];
                            check=true;
                        }
                        else if(label[j+dy1[c]][i+dx1[c]]>1){
                            if(point>label[j+dy1[c]][i+dx1[c]]){
                                lookup[point]=label[j+dy1[c]][i+dx1[c]];
                                point=label[j+dy1[c]][i+dx1[c]];
                            }
                            if(point<label[j+dy1[c]][i+dx1[c]]){
                                lookup[label[j+dy1[c]][i+dx1[c]]]=point;
                            }
                        }    
                    }
                }
            }
        }
    }