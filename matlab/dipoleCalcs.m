function [duty,m_pos_meas,m_neg_meas] = dipoleCalcs(filename,theta)
%UNTITLED Summary of this function goes here
%   Detailed explanation goes here
arguments (Input)
    filename
    theta
end

arguments (Output)
    duty
    m_pos_meas
    m_neg_meas
end

results = readtable(filename, TextType='string');

posTable = results(results.polarity == 1,:);
negTable = results(results.polarity == -1,:);

mu_0 = pi*4e-3; % G*m/A

if(contains(filename,'20cm'))
    r = 0.2; % [m]
elseif(contains(filename,'30cm'))
    r = 0.3; % [m]
else
    r = 0.0;
    fprintf('error. could not determine distance.\n');
end

if(contains(filename,'perp'))
    % m = @(B)(2*pi*B*r^3)/mu_0;
    m = @(B)(dot(B,4*pi*r^3)/(mu_0*sqrt(1+3*cos(theta+pi/2)^2)));

elseif(contains(filename,'para'))
    % m = @(B)(4*pi*B*r^3)/mu_0;
    m = @(B)(dot(B,4*pi*r^3)/(mu_0*sqrt(1+3*cos(theta)^2)));
else
    m = 0;
    fprintf('error. could not determine orientation.\n');
end
duty = posTable.duty_cycle;
B_pos = posTable.full_field.*1e-3;
I_pos = posTable.current;
B_neg = negTable.full_field.*1e-3;
I_neg = negTable.current;

m_pos_meas = zeros(1,height(posTable));
m_neg_meas = zeros(1,height(posTable));
for i=1:length(B_pos)
    m_pos_meas(i) = m(B_pos(i));
    m_neg_meas(i) = m(B_neg(i));
end

% m_pos_lin = m_pos_meas./I_pos;
% m_neg_lin = m_neg_meas./I_neg;

end