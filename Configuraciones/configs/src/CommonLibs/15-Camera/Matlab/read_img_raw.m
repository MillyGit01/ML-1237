function varargout=read_img_raw(filename)
% to read as individual variables:
%   >> [im1,im2,im3]=read_img_raw(filename);
% to read as cell array:
%   >> im=cell(1,n_imgs);
%   >> [im{:}]=read_img_raw(filename);
fid=fopen(filename,'rb');
header=char(fread(fid,8,'uchar').');
if strcmpi(header,'IMG_INFO')
    ind=1;
    while strcmpi(header,'IMG_INFO') && ind<=nargout
        nr=fread(fid,1,'int32');
        nc=fread(fid,1,'int32');
        [type,channels]=ShortTypeToMatlabType(char(fread(fid,4).'));
        d=fread(fid,nr*nc*channels,type);
        if (length(d)==nr*nc*channels && ind<=nargout)
            if (channels==1)
                varargout{ind}=reshape(d,[nc,nr]).';
            else
                for ichannel=1:channels
                    mout(:,:,ichannel)=reshape(d(ichannel:channels:end),[nc,nr]).';
                end
                varargout{ind}=mout;
            end
        end
        ind=ind+1;
        header=char(fread(fid,8,'uchar').');
    end
else
% Old style
    fseek(fid,0,'eof');
    nt=ftell(fid);
    fseek(fid,0,'bof');
    np=nt/4/2;
    nc=1920;
    nr=np/nc;
    if nargout>=1

    d=fread(fid,np,'float32');
        varargout{1}=reshape(d,[nc,nr]).';
    end
    
    if nargout>=2
        d=fread(fid,np,'int32');
        varargout{2}=reshape(d,[nc,nr]).';
    end
end
fclose(fid);
end

function [typem,nc] = ShortTypeToMatlabType(types)
    typem='';
    nc=1;
    if strcmpi(types,'FL4B')
        typem='float32';
    end

    if strcmpi(types,'FL8B')
        typem='double';
    end

    if strcmpi(types,'SI4B')
        typem='int32';
    end

    if strcmpi(types,'UI1B')
        typem='uchar';
    end

    if strcmpi(types,'UI2B')
        typem='uint16';
    end

    if strcmpi(types,'F48B')
        typem='double';
        nc=4;
    end

    if strcmpi(types,'F44B')
        typem='float32';
        nc=4;
    end

    if strcmpi(types,'F38B')
        typem='double';
        nc=3;
    end

    if strcmpi(types,'F34B')
        typem='float32';
        nc=3;
    end

end
