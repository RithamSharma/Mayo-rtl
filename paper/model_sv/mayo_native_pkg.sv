package mayo_native_pkg;
  import mayo_params_pkg::*;
  import mayo_crypto_pkg::*;

  function automatic int tri_index(input int size, input int row, input int col);
    return row*size-(row*(row-1))/2+(col-row);
  endfunction

  task automatic decode_slice(input byte_array_t packed_data, input int offset,
                              input int count, output nibble_array_t decoded);
    int i;
    decoded=new[count];
    for(i=0;i<count;i++)
      decoded[i]=(packed_data[offset+i/2]>>(4*(i%2)))&8'h0f;
  endtask

  task automatic encode_nibbles(input nibble_array_t decoded,
                                output byte_array_t packed_data);
    int i;
    packed_data=new[(decoded.size()+1)/2];
    for(i=0;i<packed_data.size();i++) packed_data[i]=0;
    for(i=0;i<decoded.size();i++)
      packed_data[i/2]|=byte'(decoded[i]<<(4*(i%2)));
  endtask

  // Round-1 stores each m-element polynomial as four bit planes, with one
  // 32-bit word per plane and per 32-coefficient leg.
  task automatic decode_bitsliced_matrix(input byte_array_t packed_data,
      input int byte_offset, input int vector_count, input int m,
      output nibble_array_t decoded);
    int vector_i, element_i, plane_i, legs, leg_i, bit_i, packed_bit;
    decoded=new[vector_count*m];
    legs=m/32;
    for(vector_i=0;vector_i<vector_count;vector_i++)
      for(element_i=0;element_i<m;element_i++) begin
        decoded[vector_i*m+element_i]=0;
        leg_i=element_i/32; bit_i=element_i%32;
        for(plane_i=0;plane_i<4;plane_i++) begin
          packed_bit=8*byte_offset+vector_i*(4*m)+32*(plane_i*legs+leg_i)+bit_i;
          decoded[vector_i*m+element_i] = decoded[vector_i*m+element_i] |
            (((packed_data[packed_bit/8] >> (packed_bit%8)) & 1) << plane_i);
        end
      end
  endtask

  task automatic encode_bitsliced_matrix(input nibble_array_t decoded,
      input int vector_count, input int m, output byte_array_t packed_data);
    int vector_i, element_i, plane_i, legs, leg_i, bit_i, packed_bit, i;
    packed_data=new[vector_count*m/2];
    for(i=0;i<packed_data.size();i++)packed_data[i]=0;
    legs=m/32;
    for(vector_i=0;vector_i<vector_count;vector_i++)
      for(element_i=0;element_i<m;element_i++) begin
        leg_i=element_i/32; bit_i=element_i%32;
        for(plane_i=0;plane_i<4;plane_i++) begin
          packed_bit=vector_i*(4*m)+32*(plane_i*legs+leg_i)+bit_i;
          packed_data[packed_bit/8] |=
            byte'(((decoded[vector_i*m+element_i] >> plane_i) & 1) << (packed_bit%8));
        end
      end
  endtask

  task automatic expand_p1_p2(input int parameter_set, input byte_array_t seed_pk,
                              output nibble_array_t p1, output nibble_array_t p2);
    byte_array_t stream;
    int m,v,o,p1_vecs,p2_vecs,i;
    m=mayo_m(parameter_set);v=mayo_v(parameter_set);o=mayo_o(parameter_set);
    p1_vecs=v*(v+1)/2;p2_vecs=v*o;
    aes128_ctr(seed_pk,mayo_p1_bytes(parameter_set)+mayo_p2_bytes(parameter_set),stream);
    decode_bitsliced_matrix(stream,0,p1_vecs,m,p1);
    decode_bitsliced_matrix(stream,mayo_p1_bytes(parameter_set),p2_vecs,m,p2);
  endtask

  task automatic compute_l(input int parameter_set, input nibble_array_t p1,
                           input nibble_array_t p2, input nibble_array_t oil,
                           output nibble_array_t l_matrix);
    int m,v,o,r,c,j,q,base;
    logic [3:0] coefficient;
    m=mayo_m(parameter_set);v=mayo_v(parameter_set);o=mayo_o(parameter_set);
    l_matrix=new[v*o*m];for(q=0;q<l_matrix.size();q++)l_matrix[q]=p2[q];
    for(r=0;r<v;r++) for(c=r+1;c<v;c++) begin
      base=tri_index(v,r,c)*m;
      for(j=0;j<o;j++) for(q=0;q<m;q++) begin
        coefficient=p1[base+q];
        l_matrix[(r*o+j)*m+q]^=gf16_mul(coefficient,oil[c*o+j]);
        l_matrix[(c*o+j)*m+q]^=gf16_mul(coefficient,oil[r*o+j]);
      end
    end
  endtask

  task automatic compute_p3_upper(input int parameter_set, input nibble_array_t p1,
                                  input nibble_array_t p2, input nibble_array_t oil,
                                  output nibble_array_t p3_upper);
    nibble_array_t po, full;
    int m,v,o,r,c,j,q,base;
    m=mayo_m(parameter_set);v=mayo_v(parameter_set);o=mayo_o(parameter_set);
    po=new[v*o*m];for(q=0;q<po.size();q++)po[q]=p2[q];
    for(r=0;r<v;r++) for(c=r;c<v;c++) begin
      base=tri_index(v,r,c)*m;
      for(j=0;j<o;j++) for(q=0;q<m;q++)
        po[(r*o+j)*m+q]^=gf16_mul(p1[base+q],oil[c*o+j]);
    end
    full=new[o*o*m];for(q=0;q<full.size();q++)full[q]=0;
    for(r=0;r<o;r++) for(c=0;c<o;c++) for(j=0;j<v;j++) for(q=0;q<m;q++)
      full[(r*o+c)*m+q]^=gf16_mul(oil[j*o+r],po[(j*o+c)*m+q]);
    p3_upper=new[(o*(o+1)/2)*m];
    for(r=0;r<o;r++) for(c=r;c<o;c++) for(q=0;q<m;q++) begin
      p3_upper[tri_index(o,r,c)*m+q]=full[(r*o+c)*m+q];
      if(r!=c)p3_upper[tri_index(o,r,c)*m+q]^=full[(c*o+r)*m+q];
    end
  endtask

  task automatic mayo_keypair_from_seed(input int parameter_set,
                                        input byte_array_t secret_seed,
                                        output byte_array_t compact_pk,
                                        output byte_array_t compact_sk,
                                        output bit ok);
    byte_array_t expanded,seed_pk,p3_packed;
    nibble_array_t oil,p1,p2,p3;
    int i,pk_seed_bytes;
    ok=0;compact_pk=new[0];compact_sk=new[0];
    if(secret_seed.size()!=mayo_sk_bytes(parameter_set) || mayo_n(parameter_set)==0) return;
    compact_sk=new[secret_seed.size()];for(i=0;i<secret_seed.size();i++)compact_sk[i]=secret_seed[i];
    pk_seed_bytes=mayo_pk_seed_bytes(parameter_set);
    shake256(secret_seed,pk_seed_bytes+mayo_o_bytes(parameter_set),expanded);
    seed_pk=new[pk_seed_bytes];for(i=0;i<pk_seed_bytes;i++)seed_pk[i]=expanded[i];
    decode_slice(expanded,pk_seed_bytes,mayo_v(parameter_set)*mayo_o(parameter_set),oil);
    expand_p1_p2(parameter_set,seed_pk,p1,p2);
    compute_p3_upper(parameter_set,p1,p2,oil,p3);
    encode_bitsliced_matrix(p3,mayo_o(parameter_set)*(mayo_o(parameter_set)+1)/2,
                            mayo_m(parameter_set),p3_packed);
    compact_pk=new[mayo_pk_bytes(parameter_set)];
    for(i=0;i<pk_seed_bytes;i++)compact_pk[i]=seed_pk[i];
    for(i=0;i<p3_packed.size();i++)compact_pk[pk_seed_bytes+i]=p3_packed[i];
    ok=1;
  endtask

  task automatic expand_public_key(input int parameter_set,input byte_array_t compact_pk,
                                   output nibble_array_t p1,output nibble_array_t p2,
                                   output nibble_array_t p3,output bit ok);
    byte_array_t seed_pk;
    int i;
    ok=0;p1=new[0];p2=new[0];p3=new[0];
    if(compact_pk.size()!=mayo_pk_bytes(parameter_set))return;
    seed_pk=new[16];for(i=0;i<16;i++)seed_pk[i]=compact_pk[i];
    expand_p1_p2(parameter_set,seed_pk,p1,p2);
    decode_bitsliced_matrix(compact_pk,16,
      mayo_o(parameter_set)*(mayo_o(parameter_set)+1)/2,mayo_m(parameter_set),p3);
    ok=1;
  endtask

  task automatic compute_rhs(input int parameter_set,input nibble_array_t sps,
                             input nibble_array_t target,output nibble_array_t result);
    nibble_array_t temp;
    logic [19:0] ft;
    logic [3:0] top;
    int m,k,i,j,q,t;
    m=mayo_m(parameter_set);k=mayo_k(parameter_set);ft=mayo_f_tail(parameter_set);
    temp=new[m];for(q=0;q<m;q++)temp[q]=0;
    for(i=k-1;i>=0;i--)for(j=i;j<k;j++)begin
      top=temp[m-1];for(q=m-1;q>0;q--)temp[q]=temp[q-1];temp[0]=0;
      for(t=0;t<5;t++)temp[t]^=gf16_mul(top,ft[4*t+:4]);
      for(q=0;q<m;q++)begin
        temp[q]^=sps[(i*k+j)*m+q];
        if(i!=j)temp[q]^=sps[(j*k+i)*m+q];
      end
    end
    result=new[m];for(q=0;q<m;q++)result[q]=target[q]^temp[q];
  endtask

  task automatic eval_public_map(input int parameter_set,input nibble_array_t signature_vector,
                                 input nibble_array_t p1,input nibble_array_t p2,input nibble_array_t p3,
                                 output nibble_array_t evaluation);
    nibble_array_t ps,sps,zero;
    int m,n,v,o,k,r,c,j,i,q,base;
    logic [3:0] coeff;
    m=mayo_m(parameter_set);n=mayo_n(parameter_set);v=mayo_v(parameter_set);
    o=mayo_o(parameter_set);k=mayo_k(parameter_set);
    ps=new[n*k*m];sps=new[k*k*m];zero=new[m];
    for(q=0;q<ps.size();q++)ps[q]=0;for(q=0;q<sps.size();q++)sps[q]=0;for(q=0;q<m;q++)zero[q]=0;
    for(r=0;r<v;r++)for(c=r;c<v;c++)begin
      base=tri_index(v,r,c)*m;
      for(j=0;j<k;j++)begin coeff=signature_vector[j*n+c];for(q=0;q<m;q++)ps[(r*k+j)*m+q]^=gf16_mul(p1[base+q],coeff);end
    end
    for(r=0;r<v;r++)for(c=0;c<o;c++)begin
      base=(r*o+c)*m;
      for(j=0;j<k;j++)begin coeff=signature_vector[j*n+v+c];for(q=0;q<m;q++)ps[(r*k+j)*m+q]^=gf16_mul(p2[base+q],coeff);end
    end
    for(r=0;r<o;r++)for(c=r;c<o;c++)begin
      base=tri_index(o,r,c)*m;
      for(j=0;j<k;j++)begin coeff=signature_vector[j*n+v+c];for(q=0;q<m;q++)ps[((v+r)*k+j)*m+q]^=gf16_mul(p3[base+q],coeff);end
    end
    for(i=0;i<k;i++)for(j=0;j<k;j++)for(r=0;r<n;r++)begin
      coeff=signature_vector[i*n+r];for(q=0;q<m;q++)sps[(i*k+j)*m+q]^=gf16_mul(coeff,ps[(r*k+j)*m+q]);
    end
    compute_rhs(parameter_set,sps,zero,evaluation);
  endtask

  task automatic mayo_verify(input int parameter_set,input byte_array_t message,
                             input byte_array_t signature,input byte_array_t compact_pk,
                             output bit valid);
    byte_array_t digest,hash_input,target_packed;
    nibble_array_t target,s,p1,p2,p3,evaluation;
    bit expanded_ok;
    int i,dbytes,sbytes;
    valid=0;
    if(signature.size()!=mayo_sig_bytes(parameter_set))return;
    expand_public_key(parameter_set,compact_pk,p1,p2,p3,expanded_ok);if(!expanded_ok)return;
    dbytes=mayo_digest_bytes(parameter_set);sbytes=mayo_salt_bytes(parameter_set);
    shake256(message,dbytes,digest);
    hash_input=new[dbytes+sbytes];
    for(i=0;i<dbytes;i++)hash_input[i]=digest[i];
    for(i=0;i<sbytes;i++)hash_input[dbytes+i]=signature[signature.size()-sbytes+i];
    shake256(hash_input,mayo_m_bytes(parameter_set),target_packed);
    decode_slice(target_packed,0,mayo_m(parameter_set),target);
    decode_slice(signature,0,mayo_k(parameter_set)*mayo_n(parameter_set),s);
    eval_public_map(parameter_set,s,p1,p2,p3,evaluation);
    valid=1;for(i=0;i<target.size();i++)if(target[i]!==evaluation[i])valid=0;
  endtask

  task automatic expand_secret_key(input int parameter_set,input byte_array_t compact_sk,
                                   output nibble_array_t oil,output nibble_array_t p1,
                                   output nibble_array_t l_matrix,output bit ok);
    byte_array_t expanded,seed_pk;
    nibble_array_t p2;
    int i;
    ok=0;oil=new[0];p1=new[0];l_matrix=new[0];
    if(compact_sk.size()!=mayo_sk_bytes(parameter_set))return;
    shake256(compact_sk,16+mayo_o_bytes(parameter_set),expanded);
    seed_pk=new[16];for(i=0;i<16;i++)seed_pk[i]=expanded[i];
    decode_slice(expanded,16,mayo_v(parameter_set)*mayo_o(parameter_set),oil);
    expand_p1_p2(parameter_set,seed_pk,p1,p2);
    compute_l(parameter_set,p1,p2,oil,l_matrix);
    ok=1;
  endtask

  task automatic compute_vl_vp1v(input int parameter_set,input nibble_array_t vinegar,
                                 input nibble_array_t l_matrix,input nibble_array_t p1,
                                 output nibble_array_t vl,output nibble_array_t vp1v);
    nibble_array_t pv;
    logic [3:0] coeff;
    int m,v,o,k,i,j,r,c,q,base;
    m=mayo_m(parameter_set);v=mayo_v(parameter_set);o=mayo_o(parameter_set);k=mayo_k(parameter_set);
    vl=new[k*o*m];pv=new[v*k*m];vp1v=new[k*k*m];
    for(q=0;q<vl.size();q++)vl[q]=0;for(q=0;q<pv.size();q++)pv[q]=0;for(q=0;q<vp1v.size();q++)vp1v[q]=0;
    for(i=0;i<k;i++)for(r=0;r<v;r++)for(c=0;c<o;c++)begin
      coeff=vinegar[i*v+r];for(q=0;q<m;q++)vl[(i*o+c)*m+q]^=gf16_mul(coeff,l_matrix[(r*o+c)*m+q]);
    end
    for(r=0;r<v;r++)for(c=r;c<v;c++)begin
      base=tri_index(v,r,c)*m;
      for(j=0;j<k;j++)begin coeff=vinegar[j*v+c];for(q=0;q<m;q++)pv[(r*k+j)*m+q]^=gf16_mul(p1[base+q],coeff);end
    end
    for(i=0;i<k;i++)for(j=0;j<k;j++)for(r=0;r<v;r++)begin
      coeff=vinegar[i*v+r];for(q=0;q<m;q++)vp1v[(i*k+j)*m+q]^=gf16_mul(coeff,pv[(r*k+j)*m+q]);
    end
  endtask

  task automatic compute_a_matrix(input int parameter_set,input nibble_array_t vl,
                                  output nibble_array_t matrix_a);
    nibble_array_t work;
    logic [19:0] ft;
    logic [3:0] top;
    int m,o,k,cols,i,j,c,q,d,t,shift,src,col;
    m=mayo_m(parameter_set);o=mayo_o(parameter_set);k=mayo_k(parameter_set);
    cols=k*o+1;ft=mayo_f_tail(parameter_set);
    matrix_a=new[m*cols];work=new[m+k*(k+1)/2];
    for(q=0;q<m*cols;q++)matrix_a[q]=0;
    shift=0;
    for(i=0;i<k;i++)for(j=k-1;j>=i;j--)begin
      for(c=0;c<o;c++)begin
        for(q=0;q<work.size();q++)work[q]=0;
        src=(j*o+c)*m;for(q=0;q<m;q++)work[q+shift]=vl[src+q];
        for(d=m+shift-1;d>=m;d--)begin top=work[d];for(t=0;t<5;t++)work[d-m+t]^=gf16_mul(top,ft[4*t+:4]);end
        col=i*o+c;for(q=0;q<m;q++)matrix_a[q*cols+col]^=work[q];
        if(i!=j)begin
          for(q=0;q<work.size();q++)work[q]=0;
          src=(i*o+c)*m;for(q=0;q<m;q++)work[q+shift]=vl[src+q];
          for(d=m+shift-1;d>=m;d--)begin top=work[d];for(t=0;t<5;t++)work[d-m+t]^=gf16_mul(top,ft[4*t+:4]);end
          col=j*o+c;for(q=0;q<m;q++)matrix_a[q*cols+col]^=work[q];
        end
      end
      shift++;
    end
  endtask

  task automatic sample_solution(input nibble_array_t matrix_a,input nibble_array_t y,
                                 input nibble_array_t randomness,input int m,input int variables,
                                 output nibble_array_t solution,output bit ok);
    nibble_array_t aug;
    logic [3:0] acc,factor,inv,tmp,u;
    int cols,row,col,k,pivot_row,chosen,pivot_col,i;
    cols=variables+1;aug=new[m*cols];solution=new[variables];
    for(i=0;i<variables;i++)solution[i]=randomness[i];
    for(row=0;row<m;row++)begin
      acc=0;
      for(col=0;col<variables;col++)begin aug[row*cols+col]=matrix_a[row*cols+col];acc^=gf16_mul(matrix_a[row*cols+col],randomness[col]);end
      aug[row*cols+variables]=y[row]^acc;
    end
    pivot_row=0;
    for(col=0;col<variables && pivot_row<m;col++)begin
      chosen=-1;for(row=pivot_row;row<m && chosen<0;row++)if(aug[row*cols+col]!=0)chosen=row;
      if(chosen>=0)begin
        if(chosen!=pivot_row)for(k=col;k<cols;k++)begin tmp=aug[pivot_row*cols+k];aug[pivot_row*cols+k]=aug[chosen*cols+k];aug[chosen*cols+k]=tmp;end
        inv=gf16_inv(aug[pivot_row*cols+col]);for(k=col;k<cols;k++)aug[pivot_row*cols+k]=gf16_mul(aug[pivot_row*cols+k],inv);
        for(row=pivot_row+1;row<m;row++)begin factor=aug[row*cols+col];for(k=col;k<cols;k++)aug[row*cols+k]^=gf16_mul(factor,aug[pivot_row*cols+k]);end
        pivot_row++;
      end
    end
    ok=(pivot_row==m);if(!ok)return;
    for(row=m-1;row>=0;row--)begin
      pivot_col=-1;for(col=0;col<variables && pivot_col<0;col++)if(aug[row*cols+col]!=0)pivot_col=col;
      u=aug[row*cols+variables];solution[pivot_col]^=u;
      for(i=0;i<row;i++)aug[i*cols+variables]^=gf16_mul(u,aug[i*cols+pivot_col]);
    end
  endtask

  task automatic mayo_sign_with_randomizer(input int parameter_set,input byte_array_t message,
                                           input byte_array_t compact_sk,input byte_array_t randomizer,
                                           output byte_array_t signature,output bit ok);
    byte_array_t digest,hash_input,salt,target_packed,vstream,encoded;
    nibble_array_t oil,p1,l_matrix,target,vinegar,vl,vp1v,y,matrix_a,r,solution,s,ox;
    bit expanded_ok,solved;
    int m,n,v,o,k,dbytes,sbytes,vbytes,rbytes,i,j,q,ctr;
    m=mayo_m(parameter_set);n=mayo_n(parameter_set);v=mayo_v(parameter_set);o=mayo_o(parameter_set);k=mayo_k(parameter_set);
    dbytes=mayo_digest_bytes(parameter_set);sbytes=mayo_salt_bytes(parameter_set);
    vbytes=mayo_v_bytes(parameter_set);rbytes=mayo_r_bytes(parameter_set);
    ok=0;signature=new[0];if(randomizer.size()!=sbytes)return;
    expand_secret_key(parameter_set,compact_sk,oil,p1,l_matrix,expanded_ok);if(!expanded_ok)return;
    shake256(message,dbytes,digest);
    hash_input=new[dbytes+sbytes+compact_sk.size()];
    for(i=0;i<dbytes;i++)hash_input[i]=digest[i];for(i=0;i<sbytes;i++)hash_input[dbytes+i]=randomizer[i];
    for(i=0;i<compact_sk.size();i++)hash_input[dbytes+sbytes+i]=compact_sk[i];
    shake256(hash_input,sbytes,salt);
    hash_input=new[dbytes+sbytes];for(i=0;i<dbytes;i++)hash_input[i]=digest[i];for(i=0;i<sbytes;i++)hash_input[dbytes+i]=salt[i];
    shake256(hash_input,mayo_m_bytes(parameter_set),target_packed);decode_slice(target_packed,0,m,target);
    solved=0;
    for(ctr=0;ctr<256 && !solved;ctr++)begin
      hash_input=new[dbytes+sbytes+compact_sk.size()+1];
      for(i=0;i<dbytes;i++)hash_input[i]=digest[i];for(i=0;i<sbytes;i++)hash_input[dbytes+i]=salt[i];
      for(i=0;i<compact_sk.size();i++)hash_input[dbytes+sbytes+i]=compact_sk[i];hash_input[hash_input.size()-1]=byte'(ctr);
      shake256(hash_input,k*vbytes+rbytes,vstream);
      vinegar=new[k*v];for(i=0;i<k;i++)for(j=0;j<v;j++)vinegar[i*v+j]=(vstream[i*vbytes+j/2]>>(4*(j%2)))&15;
      compute_vl_vp1v(parameter_set,vinegar,l_matrix,p1,vl,vp1v);compute_rhs(parameter_set,vp1v,target,y);
      compute_a_matrix(parameter_set,vl,matrix_a);decode_slice(vstream,k*vbytes,k*o,r);
      sample_solution(matrix_a,y,r,m,k*o,solution,solved);
    end
    if(!solved)return;
    s=new[k*n];ox=new[v];
    for(i=0;i<k;i++)begin
      for(q=0;q<v;q++)begin ox[q]=0;for(j=0;j<o;j++)ox[q]^=gf16_mul(oil[q*o+j],solution[i*o+j]);s[i*n+q]=vinegar[i*v+q]^ox[q];end
      for(j=0;j<o;j++)s[i*n+v+j]=solution[i*o+j];
    end
    encode_nibbles(s,encoded);signature=new[mayo_sig_bytes(parameter_set)];
    for(i=0;i<encoded.size();i++)signature[i]=encoded[i];for(i=0;i<sbytes;i++)signature[signature.size()-sbytes+i]=salt[i];
    ok=1;
  endtask

  task automatic mayo_sign(input int parameter_set,input byte_array_t message,
                           input byte_array_t compact_sk,input byte_array_t randomizer,
                           output byte_array_t signed_message,output bit ok);
    byte_array_t detached_signature;
    int i;
    mayo_sign_with_randomizer(parameter_set,message,compact_sk,randomizer,detached_signature,ok);
    if(!ok)begin signed_message=new[0];return;end
    signed_message=new[detached_signature.size()+message.size()];
    for(i=0;i<detached_signature.size();i++)signed_message[i]=detached_signature[i];
    for(i=0;i<message.size();i++)signed_message[detached_signature.size()+i]=message[i];
  endtask

  task automatic mayo_open(input int parameter_set,input byte_array_t signed_message,
                           input byte_array_t compact_pk,output byte_array_t message,
                           output bit valid);
    byte_array_t detached_signature;
    int sig_bytes,i;
    sig_bytes=mayo_sig_bytes(parameter_set);valid=0;message=new[0];
    if(signed_message.size()<sig_bytes)return;
    detached_signature=new[sig_bytes];message=new[signed_message.size()-sig_bytes];
    for(i=0;i<sig_bytes;i++)detached_signature[i]=signed_message[i];
    for(i=0;i<message.size();i++)message[i]=signed_message[sig_bytes+i];
    mayo_verify(parameter_set,message,detached_signature,compact_pk,valid);
    if(!valid)message=new[0];
  endtask
endpackage
